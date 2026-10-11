#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <raylib.h>
#include <pthread.h>
#include "tetris.h"

#define MESSAGE_LENGTH 50
#define BLOCK_SIZE 25
#define FONT_SIZE 20
#define WINDOW_W 1280
#define WINDOW_H 720
#define OFFSET_W WINDOW_W/2 - (PLAYFIELD_W * BLOCK_SIZE) - BLOCK_SIZE
#define OFFSET_H WINDOW_H/2 - (PLAYFIELD_H * BLOCK_SIZE + FONT_SIZE*3 + BLOCK_SIZE * TETROMINO_H)/2

Command
get_user_input(const char playfield[PLAYFIELD_H][PLAYFIELD_W], 
        Tetromino* curr_tetromino)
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
render_game(const char playfield1[PLAYFIELD_H][PLAYFIELD_W], 
        const char playfield2[PLAYFIELD_H][PLAYFIELD_W], 
        const Tetromino tetromino)
{
        int offset_w = OFFSET_W;
        int offset_h = OFFSET_H;
        int font_size = FONT_SIZE;

        // draw vertical line at center of game window
        DrawLine(WINDOW_W/2, 0, WINDOW_W/2, WINDOW_H, LIGHTGRAY);

        // playfield player 1
        DrawText("Player 1", offset_w, offset_h, font_size, BLACK);
        offset_h += font_size;
        DrawText("Score: 12345", offset_w, offset_h, font_size, BLACK);
        offset_h += font_size*2;
        for (int i = 0; i < PLAYFIELD_H; i++)
        {
                for (int j = 0; j < PLAYFIELD_W; j++)
                {
                        DrawRectangleLines(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, LIGHTGRAY);

                        // fixed pieces
                        if (playfield1[i][j] != 0)
                        {
                                DrawRectangle(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, DARKGRAY);
                        }
                }
        }

        // current tetromino player 1
        for (int i = 0; i < TETROMINO_H; i++)
        {
                for (int j = 0; j < TETROMINO_W; j++)
                {
                        if (GET_BLOCK((&tetromino), i, j))
                        {
                                int px = tetromino.x + j;
                                int py = tetromino.y + i;

                                if (py >= 0 && py < PLAYFIELD_H && px >= 0 && px < PLAYFIELD_W)
                                {
                                        DrawRectangle(px * BLOCK_SIZE + offset_w, py * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, BLUE);
                                }
                        }
                }
        }

        // show next piece
        Tetromino next_piece = tetromino;
        next_piece.rotation = 0;
        next_piece.type = (next_piece.type + 1) % TETROMINO_TYPE;

        // next piece label
        offset_h += font_size;
        DrawText("Next Piece", offset_w, PLAYFIELD_H * BLOCK_SIZE + offset_h, font_size, BLACK);
        offset_h += font_size;
        for (int i = 0; i < TETROMINO_H; i++)
        {
                for (int j = 0; j < TETROMINO_W; j++)
                {
                        if (GET_BLOCK((&next_piece), i, j))
                        {
                                DrawRectangle(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + PLAYFIELD_H * BLOCK_SIZE + offset_h + font_size, BLOCK_SIZE, BLOCK_SIZE, BLUE);
                        }
                }
        }

        // playfield player 2
        offset_h = OFFSET_H;
        offset_w += PLAYFIELD_W * BLOCK_SIZE + BLOCK_SIZE*2;
        // second player label
        DrawText("Player 2", offset_w, offset_h, font_size, BLACK);
        offset_h += font_size;
        DrawText("Score: 0", offset_w, offset_h, font_size, BLACK);
        offset_h += font_size*2;
        for (int i = 0; i < PLAYFIELD_H; i++)
        {
                for (int j = 0; j < PLAYFIELD_W; j++)
                {
                        DrawRectangleLines(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, LIGHTGRAY);

                        // fixed pieces
                        if (playfield2[i][j] != 0)
                        {
                                DrawRectangle(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + offset_h, BLOCK_SIZE, BLOCK_SIZE, DARKGRAY);
                        }
                }
        }

        // show next piece
        Tetromino next_piece2 = tetromino;
        next_piece2.rotation = 0;
        next_piece2.type = 0;
        // next piece label
        offset_h += font_size;
        DrawText("Next Piece", offset_w, PLAYFIELD_H * BLOCK_SIZE + offset_h, font_size, BLACK);
        offset_h += font_size;
        for (int i = 0; i < TETROMINO_H; i++)
        {
                for (int j = 0; j < TETROMINO_W; j++)
                {
                        if (GET_BLOCK((&next_piece2), i, j))
                        {
                                DrawRectangle(j * BLOCK_SIZE + offset_w, i * BLOCK_SIZE + PLAYFIELD_H * BLOCK_SIZE + offset_h + font_size, BLOCK_SIZE, BLOCK_SIZE, RED);
                        }
                }
        }
}

void
set_message(char *string, const GameEvent event)
{
        if (event == DOUBLE_CLEAR_LINE)
        {
                sprintf(string, "DOUBLE_LINE_CLEAR");
        }
        else if (event == TRIPLE_CLEAR_LINE)
        {
                sprintf(string, "TRIPLE_LINE_CLEAR");
        }
        else if (event == TETRIS_CLEAR_LINE)
        {
                sprintf(string, "TETRIS");
        }
        else if (event == GAME_OVER)
        {
                sprintf(string, "GAME_OVER");
        }
}

void*
recv_from_server_thread(void *args)
{
        GameEvent event = NONE;
        while (event != GAME_OVER)
        {
                int client_socket = *((int *)args);
                char string[MESSAGE_LENGTH];
                int bytes = recv(client_socket, string, MESSAGE_LENGTH * sizeof(char), 0);
                if (bytes > 0)
                {
                    printf("RECV FROM SERVER: %s\n", string);
                }
        }

        return NULL;
}

int
set_server_connection(char **argv)
{
        struct sockaddr_in server_address;
        char string[MESSAGE_LENGTH];
        pthread_t recv_thread;

        // socket()
        int client_socket = socket(AF_INET,SOCK_STREAM,0);

        bzero((char *)&server_address,sizeof(server_address));
        server_address.sin_family = AF_INET;
        server_address.sin_port = htons(atoi(argv[2]));
        server_address.sin_addr.s_addr = inet_addr(argv[1]);

        // connect()
        if (connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
            perror("Connection failed (is the server running?)");
            close(client_socket);
            exit(1);
        }

        // get pieces sequence seed from server
        int bytes_received = recv(client_socket, string, MESSAGE_LENGTH * sizeof(char), 0);
        if (bytes_received <= 0) {
            perror("Failed to receive initial seed from server");
            close(client_socket);
            exit(1);
        }

        printf("SEED: %s\n", string); 

        // recv thread
        pthread_create(&recv_thread, NULL, recv_from_server_thread, (void *)&client_socket);
        return client_socket;
}

int
main(int argc, char **argv)
{
        if (argc != 3)
        {
                printf("%s <server_ip> <server_port>\n", argv[0]);
                return 1;
        }

        char string[MESSAGE_LENGTH];
        int client_socket = set_server_connection(argv);

        char playfield1[PLAYFIELD_H][PLAYFIELD_W] = { 0 };
        char playfield2[PLAYFIELD_H][PLAYFIELD_W] = { 0 };
        Tetromino tetromino = { 0 };

        InitWindow(WINDOW_W, WINDOW_H, "Multiplayer Tetris");
        SetTargetFPS(30);

        spawn_tetromino(&tetromino, playfield1);
        while (!WindowShouldClose())
        {
                resolve_user_input(playfield1, &tetromino, get_user_input(playfield1, &tetromino));
                GameEvent event = update_tetromino_position(GetFrameTime(), playfield1, &tetromino);
                if (event != NONE)
                {
                        set_message(string, event);
                        send(client_socket, string, (strlen(string) + 1) * sizeof(char), 0);
                        send(client_socket, playfield1, (strlen(string) + 1) * sizeof(char), 0);
                        printf("MENSAGEM ENVIADA PARA SERVER: %s\n", string); 
                }

                BeginDrawing();
                ClearBackground(RAYWHITE);

                render_game(playfield1, playfield2, tetromino);

                EndDrawing();
        }
        CloseWindow();

        close(client_socket);
        return 0;
}
