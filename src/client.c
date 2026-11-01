#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <raylib.h>
#include <pthread.h>

#include "tetris.h"
#include "menu.c"

#define MESSAGE_LENGTH 300
#define BLOCK_SIZE 25
#define FONT_SIZE 20
#define WINDOW_W 1280
#define WINDOW_H 720
#define OFFSET_W WINDOW_W/2 - (PLAYFIELD_W * BLOCK_SIZE) - BLOCK_SIZE
#define OFFSET_H WINDOW_H/2 - (PLAYFIELD_H * BLOCK_SIZE + FONT_SIZE*3 + BLOCK_SIZE * TETROMINO_H)/2

typedef struct {
    int client_socket;
    PlayerState *opponent_state;
} ThreadArgs;

Command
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

void
render_game(const PlayerState* curr_state,
        const PlayerState* opponent_state)
{
    int offset_w = OFFSET_W;
    int offset_h = OFFSET_H;
    int font_size = FONT_SIZE;
    
    const Tetromino *tetromino = &curr_state->tetromino;

    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawLine(WINDOW_W / 2, 0, WINDOW_W / 2, WINDOW_H, LIGHTGRAY);

    // --- PLAYER 1 (LOCAL) ---
    DrawText(curr_state->name, offset_w, offset_h, font_size, BLACK);
    offset_h += font_size;
    DrawText(TextFormat("Score: %08i", curr_state->score), offset_w, offset_h, font_size, BLACK);
    offset_h += font_size * 2;

    for (int i = 0; i < PLAYFIELD_H; i++)
    {
        for (int j = 0; j < PLAYFIELD_W; j++)
        {
            DrawRectangleLines(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, LIGHTGRAY);

            if (curr_state->playfield[i][j] != 0)
            {
                DrawRectangle(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, DARKGRAY);
            }
        }
    }

    for (int i = 0; i < TETROMINO_H; i++)
    {
        for (int j = 0; j < TETROMINO_W; j++)
        {
            if (GET_BLOCK(tetromino, i, j))
            {
                int px = tetromino->x + j;
                int py = tetromino->y + i;

                if (py >= 0 && py < PLAYFIELD_H && px >= 0 && px < PLAYFIELD_W)
                {
                    DrawRectangle(px * BLOCK_SIZE + offset_w, py * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, BLUE);
                }
            }
        }
    }

    Tetromino next_piece = *tetromino;
    next_piece.rotation = 0;
    next_piece.type = curr_state->next_piece_type;

    offset_h += font_size;
    DrawText("Next Piece", offset_w, PLAYFIELD_H * BLOCK_SIZE + offset_h, font_size, BLACK);
    offset_h += font_size;
    
    for (int i = 0; i < TETROMINO_H; i++)
    {
        for (int j = 0; j < TETROMINO_W; j++)
        {
            if (GET_BLOCK(&next_piece, i, j))
            {
                DrawRectangle(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + PLAYFIELD_H * BLOCK_SIZE + offset_h + font_size, BLOCK_SIZE, BLOCK_SIZE, BLUE);
            }
        }
    }

    // --- PLAYER 2 (OPPONENT) ---
    offset_h = OFFSET_H;
    offset_w += PLAYFIELD_W * BLOCK_SIZE + BLOCK_SIZE * 2;
    
    DrawText(opponent_state->name, offset_w, offset_h, font_size, BLACK);
    offset_h += font_size;
    DrawText(TextFormat("Score: %08i", opponent_state->score), offset_w, offset_h, font_size, BLACK);
    offset_h += font_size * 2;
    
    for (int i = 0; i < PLAYFIELD_H; i++)
    {
        for (int j = 0; j < PLAYFIELD_W; j++)
        {
            DrawRectangleLines(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, LIGHTGRAY);

            if (opponent_state->playfield[i][j] != 0)
            {
                DrawRectangle(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, DARKGRAY);
            }
        }
    }

    const Tetromino *opponent_tetromino = &opponent_state->tetromino;
    for (int i = 0; i < TETROMINO_H; i++)
    {
        for (int j = 0; j < TETROMINO_W; j++)
        {
            if (GET_BLOCK(opponent_tetromino, i, j))
            {
                int px = opponent_tetromino->x + j;
                int py = opponent_tetromino->y + i;

                if (py >= 0 && py < PLAYFIELD_H && px >= 0 && px < PLAYFIELD_W)
                {
                    DrawRectangle(px * BLOCK_SIZE + offset_w, py * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, BLUE);
                }
            }
        }
    }

    Tetromino next_piece2 = opponent_state->tetromino;
    next_piece2.rotation = 0;
    next_piece2.type = opponent_state->next_piece_type;
    
    offset_h += font_size;
    DrawText("Next Piece", offset_w, PLAYFIELD_H * BLOCK_SIZE + offset_h, font_size, BLACK);
    offset_h += font_size;
    
    for (int i = 0; i < TETROMINO_H; i++)
    {
        for (int j = 0; j < TETROMINO_W; j++)
        {
            if (GET_BLOCK(&next_piece2, i, j))
            {
                DrawRectangle(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + PLAYFIELD_H * BLOCK_SIZE + offset_h + font_size, BLOCK_SIZE, BLOCK_SIZE, RED);
            }
        }
    }

    EndDrawing();
}

void*
recv_from_server_thread(void *args)
{
    ThreadArgs *thread_args = (ThreadArgs *)args;
    GameEvent event = NONE;

    while (event != GAME_OVER)
    {
        int client_socket = thread_args->client_socket;
        char string[MESSAGE_LENGTH] = {0};

        int bytes = recv(client_socket, string, (MESSAGE_LENGTH - 1) * sizeof(char), 0);
        if (bytes > 0)
        {
            string[bytes] = '\0';
            printf("RECV FROM SERVER: %s\n", string);
            deserialize_string_to_player_state(string, thread_args->opponent_state);
            event = thread_args->opponent_state->event;
        }
        else if (bytes <= 0)
        {
            break;
        }
    }

    free(thread_args);
    return NULL;
}

int
try_connect_server(const char *ip, int port, PlayerState *opponent_state, char *error_out)
{
    struct sockaddr_in server_address;
    char string[MESSAGE_LENGTH];
    pthread_t recv_thread;

    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        snprintf(error_out, 64, "Socket creation failed");
        return -1;
    }

    int flags = fcntl(client_socket, F_GETFL, 0);
    fcntl(client_socket, F_SETFL, flags | O_NONBLOCK);

    bzero((char *)&server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    server_address.sin_addr.s_addr = inet_addr(ip);

    int res = connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    if (res < 0 && errno != EINPROGRESS) {
        snprintf(error_out, 64, "Connection refused");
        close(client_socket);
        return -1;
    }

    fd_set myset;
    struct timeval tv;
    FD_ZERO(&myset);
    FD_SET(client_socket, &myset);
    tv.tv_sec = 2;
    tv.tv_usec = 0;

    res = select(client_socket + 1, NULL, &myset, NULL, &tv);
    if (res <= 0) {
        snprintf(error_out, 64, "Connection timed out");
        close(client_socket);
        return -1;
    }

    fcntl(client_socket, F_SETFL, flags);

    int bytes_received = recv(client_socket, string, MESSAGE_LENGTH * sizeof(char), 0);
    if (bytes_received <= 0) {
        snprintf(error_out, 64, "Failed to receive seed");
        close(client_socket);
        return -1;
    }

    ThreadArgs *thread_args = malloc(sizeof(ThreadArgs));
    thread_args->client_socket = client_socket;
    thread_args->opponent_state = opponent_state;
    pthread_create(&recv_thread, NULL, recv_from_server_thread, (void *)thread_args);

    return client_socket;
}

int
main(int argc, char **argv)
{
    char string[MESSAGE_LENGTH];
    PlayerState curr_state = { 0 };
    PlayerState opponent_state = { 0 };
    int client_socket = -1;

    InitWindow(WINDOW_W, WINDOW_H, "Multiplayer Tetris");
    SetTargetFPS(60);

    Menu menu = { 
        .textBox = (Rectangle){ WINDOW_W/2.0f - 100, 100, 225, 50 },
        .textBox2 = (Rectangle){ WINDOW_W/2.0f - 100, 200, 225, 50 },
        .textBox3 = (Rectangle){ WINDOW_W/2.0f - 100, 300, 225, 50 },
        .is_active = true,
        .state = MENU_STATE_INPUT,
        .letterCount = 0,
        .letterCount2 = 0,
        .mouseOnText = false,
        .mouseOnText2 = false,
        .framesCounter = 0
    };
    menu.server[0] = '\0';
    menu.port[0] = '\0';

    spawn_tetromino(&curr_state.tetromino, curr_state.playfield);

    while (!WindowShouldClose())
    {
        if (menu.is_active)
        {
            update_menu(&menu);

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), menu.textBox3))
            {
                menu.state = MENU_STATE_CONNECTING;
                render_menu(menu);

                int port_num = atoi(menu.port);
                client_socket = try_connect_server(menu.server, port_num, &opponent_state, menu.error_message);

                if (client_socket >= 0)
                {
                    menu.is_active = false; // Successfully connected, enter game loop!
                }
                else
                {
                    menu.state = MENU_STATE_ERROR; // Show error message on menu
                }
            }

            render_menu(menu);
            continue;
        }

        resolve_user_input(curr_state.playfield, &curr_state.tetromino, get_user_input());
        GameEvent event = update_tetromino_position(GetFrameTime(), curr_state.playfield, &curr_state.tetromino, &curr_state.score);

        curr_state.next_piece_type = (curr_state.tetromino.type + 1) % TETROMINO_TYPE;
        curr_state.event = event;
        // todo: let server assign player names
        snprintf(curr_state.name, sizeof(curr_state.name), "Player");

        serialize_player_state_to_string(&curr_state, string, MESSAGE_LENGTH);
        send(client_socket, string, (strlen(string) + 1) * sizeof(char), 0);

        render_game(&curr_state, &opponent_state);
    }

    CloseWindow();
    if (client_socket != -1) close(client_socket);
    return 0;
}
