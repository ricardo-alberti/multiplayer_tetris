#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <pthread.h>

#include <raylib.h>

#include "tetris.h"
#include "render.c"

#define MESSAGE_LENGTH 300

typedef struct {
    int client_socket;
    pthread_mutex_t *state_mutex;
    PlayerState *opponent_state;
    PlayerState *curr_state;
} ThreadArgs;

typedef struct {
    char bag[TETROMINO_TYPE];
    int garbage_buffer;
    Menu *menu;
    pthread_mutex_t *state_mutex;
    PlayerState *opponent_state;
    PlayerState *curr_state;
} GameContext;

static Command get_user_input();
static void* recv_from_server_thread(void *args);
static int try_connect_server(const char *ip, int port, char *error_out, char seed[TETROMINO_TYPE]);
static inline void run_main_menu(GameContext *ctx, int* client_socket, pthread_t* thread, bool* thread_active);

int
main(int argc, char **argv)
{
    char string[MESSAGE_LENGTH];
    int client_socket = -1;
    pthread_t recv_thread;
    bool recv_thread_active = false;
    pthread_mutex_t state_mutex;
    pthread_mutex_init(&state_mutex, NULL);

    // init playerstates
    int garbage_buffer = 0;
    PlayerState curr_state = (PlayerState) {.event = NONE };
    PlayerState opponent_state = (PlayerState) {.event = NONE };
    spawn_tetromino(&curr_state.piece_idx, &curr_state.tetromino, curr_state.playfield);

    // init main menu
    Menu menu = { .is_active = true };
    update_menu_layout(&menu);
    fill_menu_fields_with_args(argc, argv, &menu);

    GameContext ctx = (GameContext) {
        .bag = { 0 },
        .menu = &menu,
        .state_mutex = &state_mutex,
        .curr_state = &curr_state,
        .opponent_state = &opponent_state
    };

    // init audio device
    InitAudioDevice();              
    Music music = LoadMusicStream("resources/tetris_theme.mp3");
    PlayMusicStream(music);

    InitWindow(WINDOW_W, WINDOW_H, "Multiplayer Tetris");
    SetTargetFPS(30);
    while (!WindowShouldClose())
    {
        PlayerState opp_snapshot;
        pthread_mutex_lock(&state_mutex);
        opp_snapshot = opponent_state;

        int lines = (int)opp_snapshot.event;
        garbage_buffer += lines < PIECE_FALL ? lines : 0;
        if (opponent_state.event > GAME_OVER) opponent_state.event = NONE;
        if (curr_state.event == PIECE_SPAWN && garbage_buffer > 0)
        {
            add_garbage_lines(curr_state.playfield, &garbage_buffer);
        }

        pthread_mutex_unlock(&state_mutex);

        // game over menu
        if (curr_state.event == GAME_OVER || opp_snapshot.event == GAME_OVER)
        {
            update_game_over_menu(&menu.is_active, &curr_state.event, &opp_snapshot.event);
            pthread_mutex_lock(&state_mutex);
            opponent_state.event = opp_snapshot.event;
            pthread_mutex_unlock(&state_mutex);

            render_game_over_menu(curr_state.event, opp_snapshot.event);
            continue;
        }

        // main menu
        if (menu.is_active)
        {
            run_main_menu(&ctx, &client_socket, &recv_thread, &recv_thread_active);
            continue;
        }

        UpdateMusicStream(music);

        // update game based on user input
        resolve_user_input(curr_state.playfield, &curr_state.tetromino, get_user_input());
        curr_state.event = update_tetromino_position(&curr_state.piece_idx,
                GetFrameTime(),
                curr_state.playfield,
                &curr_state.tetromino,
                &curr_state.score);

        curr_state.tetromino.type = ctx.bag[curr_state.piece_idx] - '0';

        // serialize player state and send to server
        if (curr_state.event != NONE)
        {
            serialize_player_state_to_string(&curr_state, string, MESSAGE_LENGTH);
            if (client_socket >= 0)
            {
                send(client_socket, string, (strlen(string) + 1) * sizeof(char), 0);
            }
        }

        render_game(&curr_state, &opp_snapshot, ctx.bag);
    }

    if (client_socket >= 0)
    {
        shutdown(client_socket, SHUT_RDWR);
        close(client_socket);
    }
    if (recv_thread_active)
    {
        pthread_join(recv_thread, NULL);
    }

    pthread_mutex_destroy(&state_mutex);

    UnloadMusicStream(music);
    CloseAudioDevice();

    CloseWindow();
    return 0;
}

static void*
recv_from_server_thread(void *args)
{
    ThreadArgs *thread_args = (ThreadArgs *)args;
    int client_socket = thread_args->client_socket;
    pthread_mutex_t *mtx = thread_args->state_mutex;

    while (1)
    {
        pthread_mutex_lock(mtx);
        int opp_ev = thread_args->opponent_state->event;
        int cur_ev = thread_args->curr_state->event;
        pthread_mutex_unlock(mtx);

        if (opp_ev == GAME_OVER || cur_ev == GAME_OVER)
        {
            break;
        }

        char string[MESSAGE_LENGTH] = { 0 };

        int bytes = recv(client_socket, string, (MESSAGE_LENGTH - 1) * sizeof(char), 0);
        if (bytes > 0) {
            string[bytes] = '\0';
            printf("RECV FROM SERVER: %s\n", string);

            pthread_mutex_lock(mtx);
            deserialize_string_to_player_state(string, thread_args->opponent_state);
            pthread_mutex_unlock(mtx);
            continue;
        }

        pthread_mutex_lock(mtx);
        thread_args->opponent_state->event = GAME_OVER;
        pthread_mutex_unlock(mtx);
        break;
    }

    free(thread_args);
    return NULL;
}

static int
try_connect_server(const char *ip, int port, char *error_out, char seed[TETROMINO_TYPE])
{
    struct sockaddr_in server_address;
    char string[MESSAGE_LENGTH];

    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0)
    {
        snprintf(error_out, 64, "Socket creation failed");
        return -1;
    }

    int flags = fcntl(client_socket, F_GETFL, 0);
    fcntl(client_socket, F_SETFL, flags | O_NONBLOCK);

    bzero((char *)&server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    server_address.sin_addr.s_addr = inet_addr(ip);

    int res = connect(client_socket,
            (struct sockaddr *)&server_address,
            sizeof(server_address));

    if (res < 0 && errno != EINPROGRESS)
    {
        snprintf(error_out, 64, "Connection refused");
        close(client_socket);
        return -1;
    }

    fd_set myset;
    struct timeval tv;
    FD_ZERO(&myset);
    FD_SET(client_socket, &myset);
    tv.tv_sec = 5;
    tv.tv_usec = 0;

    // test connection
    res = select(client_socket + 1, NULL, &myset, NULL, &tv);
    if (res <= 0)
    {
        snprintf(error_out, 64, "Connection timed out");
        close(client_socket);
        return -1;
    }

    // non blocking recv
    fcntl(client_socket, F_SETFL, flags);
    int bytes_received = recv(client_socket, string, (MESSAGE_LENGTH - 1) * sizeof(char), 0);
    if (bytes_received <= 0)
    {
        snprintf(error_out, 64, "Failed to receive seed");
        close(client_socket);
        return -1;
    }

    memcpy(seed, string, TETROMINO_TYPE);
    printf("SEED RECEBIDA: %s\n", seed);
    return client_socket;
}

static Command
get_user_input()
{
    Command command = NOP;

    if (IsKeyPressed(KEY_A)) 
    {
        command = MOVE_LEFT;
    }
    else if (IsKeyPressed(KEY_D))
    {
        command = MOVE_RIGHT;
    }
    else if (IsKeyPressed(KEY_S))
    {
        command = MOVE_DOWN;
    }
    else if (IsKeyPressed(KEY_W))
    {
        command = ROTATE_CW;
    }
    else if (IsKeyPressed(KEY_E))
    {
        command = ROTATE_CCW;
    }
    else if (IsKeyPressed(KEY_SPACE))
    {
        command = HARD_DROP;
    }

    return command;
}

static inline void
run_main_menu(GameContext *ctx, int *client_socket, pthread_t *recv_thread, bool *recv_thread_active)
{
    Menu *menu = ctx->menu;
    PlayerState *player_state = ctx->curr_state;
    PlayerState *opponent_state = ctx->opponent_state;
    pthread_mutex_t *mtx = ctx->state_mutex;

    update_menu(menu);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
        && CheckCollisionPointRec(GetMousePosition(), menu->textBoxButton))
    {
        menu->state = MENU_STATE_CONNECTING;
        render_menu(*menu);

        if (*client_socket >= 0)
        {
            shutdown(*client_socket, SHUT_RDWR);
            close(*client_socket);
            *client_socket = -1;
        }
        if (*recv_thread_active)
        {
            pthread_join(*recv_thread, NULL);
            *recv_thread_active = false;
        }

        *client_socket = try_connect_server(menu->server, atoi(menu->port), menu->error_message, ctx->bag);

        menu->state = MENU_STATE_ERROR;
        if (*client_socket >= 0)
        {
            menu->is_active = false;
            menu->state = MENU_STATE_INPUT;

            reset_state(player_state);
            snprintf(player_state->name, sizeof(player_state->name), menu->name);

            pthread_mutex_lock(mtx);
            reset_state(opponent_state);
            pthread_mutex_unlock(mtx);

            // listen server
            ThreadArgs *thread_args = malloc(sizeof(ThreadArgs));
            if (thread_args != NULL)
            {
                thread_args->client_socket = *client_socket;
                thread_args->state_mutex = mtx;
                thread_args->opponent_state = opponent_state;
                thread_args->curr_state = player_state;

                if (pthread_create(recv_thread, NULL, recv_from_server_thread, (void *)thread_args) == 0)
                {
                    *recv_thread_active = true;
                }
                else
                {
                    free(thread_args);
                    shutdown(*client_socket, SHUT_RDWR);
                    close(*client_socket);
                    *client_socket = -1;
                    menu->is_active = true;
                    snprintf(menu->error_message, sizeof(menu->error_message), "Failed to start receive thread");
                }
            }
            return;
        }
    }

    render_menu(*menu);
}
