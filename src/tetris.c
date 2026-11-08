#include <stdio.h>
#include <stdlib.h>
#include "tetris.h"

const char shape[TETROMINO_TYPE][TETROMINO_ROTATION][TETROMINO_H][TETROMINO_W] = 
{
    // T-Tetromino
    {
        {
            { 0, 1, 0, 0 },
            { 1, 1, 1, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 } 
        },
        { 
            { 0, 1, 0, 0 },
            { 0, 1, 1, 0 },
            { 0, 1, 0, 0 },
            { 0, 0, 0, 0 } 
        },
        { 
            { 0, 0, 0, 0 },
            { 1, 1, 1, 0 },
            { 0, 1, 0, 0 },
            { 0, 0, 0, 0 } 
        },
        { 
            { 0, 1, 0, 0 },
            { 1, 1, 0, 0 },
            { 0, 1, 0, 0 },
            { 0, 0, 0, 0 } 
        }
    },

    // I-Tetromino
    {
        {
            { 0, 0, 0, 0 },
            { 1, 1, 1, 1 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 0, 1, 0 },
            { 0, 0, 1, 0 },
            { 0, 0, 1, 0 },
            { 0, 0, 1, 0 }
        },
        {
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 1, 1, 1, 1 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 1, 0, 0 },
            { 0, 1, 0, 0 },
            { 0, 1, 0, 0 },
            { 0, 1, 0, 0 }
        }
    },

    // J-Tetromino
    {
        {
            { 1, 0, 0, 0 },
            { 1, 1, 1, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 1, 1, 0 },
            { 0, 1, 0, 0 },
            { 0, 1, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 0, 0, 0 },
            { 1, 1, 1, 0 },
            { 0, 0, 1, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 1, 0, 0 },
            { 0, 1, 0, 0 },
            { 1, 1, 0, 0 },
            { 0, 0, 0, 0 }
        }
    },

    // L-Tetromino
    {
        {
            { 0, 0, 1, 0 },
            { 1, 1, 1, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 1, 0, 0 },
            { 0, 1, 0, 0 },
            { 0, 1, 1, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 0, 0, 0 },
            { 1, 1, 1, 0 },
            { 1, 0, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 1, 1, 0, 0 },
            { 0, 1, 0, 0 },
            { 0, 1, 0, 0 },
            { 0, 0, 0, 0 }
        }
    },

    // O-Tetromino
    {
        {
            { 0, 1, 1, 0 },
            { 0, 1, 1, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 1, 1, 0 },
            { 0, 1, 1, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 1, 1, 0 },
            { 0, 1, 1, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 1, 1, 0 },
            { 0, 1, 1, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        }
    },

    // S-Tetromino
    {
        {
            { 0, 1, 1, 0 },
            { 1, 1, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 1, 0, 0 },
            { 0, 1, 1, 0 },
            { 0, 0, 1, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 0, 0, 0 },
            { 0, 1, 1, 0 },
            { 1, 1, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 1, 0, 0, 0 },
            { 1, 1, 0, 0 },
            { 0, 1, 0, 0 },
            { 0, 0, 0, 0 }
        }
    },

    // Z-Tetromino
    {
        {
            { 1, 1, 0, 0 },
            { 0, 1, 1, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 0, 1, 0 },
            { 0, 1, 1, 0 },
            { 0, 1, 0, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 0, 0, 0 },
            { 1, 1, 0, 0 },
            { 0, 1, 1, 0 },
            { 0, 0, 0, 0 }
        },
        {
            { 0, 1, 0, 0 },
            { 1, 1, 0, 0 },
            { 1, 0, 0, 0 },
            { 0, 0, 0, 0 }
        }
    }
};

void
serialize_player_state_to_string(const PlayerState *state, char *string, size_t max_length)
{
        int offset = snprintf(string, max_length, "%s %d %d %d %d %d %d %d", 
                state->name, state->score, state->next_piece_type, state->event,
                state->tetromino.x, state->tetromino.y, state->tetromino.type, state->tetromino.rotation);
        
        for (int i = 0; i < PLAYFIELD_H && offset < (int)max_length; i++)
        {
                for (int j = 0; j < PLAYFIELD_W && offset < (int)max_length; j++)
                {
                        offset += snprintf(string + offset, max_length - offset, "%d", state->playfield[i][j]);
                }
        }
}

void
deserialize_string_to_player_state(const char *string, PlayerState *state)
{
    if (string == NULL || string[0] == '\0') {
        memset(state, 0, sizeof(PlayerState));
        return;
    }

    int temp_event;
    int matched = sscanf(string, "%s %d %d %d %d %d %d %d", 
        state->name, &state->score, &state->next_piece_type, &temp_event,
        &state->tetromino.x, &state->tetromino.y, &state->tetromino.type, &state->tetromino.rotation);

    if (matched < 8) {
        memset(state, 0, sizeof(PlayerState));
        return;
    }

    state->event = (GameEvent)temp_event;

    if (state->tetromino.type < 0 || state->tetromino.type >= TETROMINO_TYPE) {
        state->tetromino.type = 0;
    }
    if (state->tetromino.rotation < 0 || state->tetromino.rotation >= TETROMINO_ROTATION) {
        state->tetromino.rotation = 0;
    }

    const char *playfield_str = string + strlen(string) - (PLAYFIELD_H * PLAYFIELD_W);
    for (int i = 0; i < PLAYFIELD_H; i++)
    {
        for (int j = 0; j < PLAYFIELD_W; j++)
        {
            int index = i * PLAYFIELD_W + j;
            if (playfield_str >= string && playfield_str[index] >= '0' && playfield_str[index] <= '9') {
                state->playfield[i][j] = playfield_str[index] - '0';
            }
        }
    }
}

void
print_player_state(const PlayerState *state)
{
        printf("Name: %s\n", state->name);
        printf("Score: %d\n", state->score);
        printf("Next Piece Type: %d\n", state->next_piece_type);
        printf("Event: %d\n", state->event);
        printf("Playfield:\n");
        for (int i = 0; i < PLAYFIELD_H; i++)
        {
                for (int j = 0; j < PLAYFIELD_W; j++)
                {
                        printf("%d ", state->playfield[i][j]);
                }
                printf("\n");
        }
}


void
draw_tetromino(const Tetromino* curr_tetromino, char playfield[PLAYFIELD_H][PLAYFIELD_W])
{
    for (int i = 0; i < TETROMINO_H; ++i)
    {
        for (int j = 0; j < TETROMINO_W; ++j)
        {
            if (GET_BLOCK(curr_tetromino, i, j) != 0)
            {
                int row = i + curr_tetromino->y;
                int col = j + curr_tetromino->x;
                if (row >= 0 && row < PLAYFIELD_H && col >= 0 && col < PLAYFIELD_W)
                {
                    playfield[row][col] = GET_BLOCK(curr_tetromino, i, j);
                }
            }
        }
    }
}

void 
print_playfield(const char playfield[PLAYFIELD_H][PLAYFIELD_W],
        const Tetromino* curr_tetromino)
{
        // clear screen
        printf("\033[H\033[J");

        char temp_playfield[PLAYFIELD_H][PLAYFIELD_W];

        // copy playfield to temp_playfield
        for (int i = 0; i < PLAYFIELD_H; ++i)
        {
            for (int j = 0; j < PLAYFIELD_W; ++j)
            {
                    temp_playfield[i][j] = playfield[i][j];
            }
        }

        draw_tetromino(curr_tetromino, temp_playfield);

        for (int i = 0; i < PLAYFIELD_H; ++i)
        {
                for (int j = 0; j < PLAYFIELD_W; ++j)
                {
                        printf("%c ", temp_playfield[i][j] == 1 ? '@' : '_' );
                }
                printf("\n");
        }
}

bool
detect_collision(const Tetromino* curr_tetromino, const char playfield[PLAYFIELD_H][PLAYFIELD_W])
{
    for (int i = 0; i < TETROMINO_H; ++i)
    {
        for (int j = 0; j < TETROMINO_W; ++j)
        {
            if (GET_BLOCK(curr_tetromino, i, j) != 0)
            {
                int row = i + curr_tetromino->y;
                int col = j + curr_tetromino->x;
                if (row >= PLAYFIELD_H || col < 0 || col >= PLAYFIELD_W || playfield[row][col] != 0
                    || playfield[row][col] + GET_BLOCK(curr_tetromino, i, j)  > 1)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

GameEvent
spawn_tetromino(Tetromino* curr_tetromino, const char playfield[PLAYFIELD_H][PLAYFIELD_W])
{
    curr_tetromino->y = 0;
    curr_tetromino->x = 3;
    curr_tetromino->type = (curr_tetromino->type + 1) % TETROMINO_TYPE;
    curr_tetromino->rotation = 0;

    if (detect_collision(curr_tetromino, playfield))
    {
        return GAME_OVER;
    }

    return NONE;
}

GameEvent
clear_lines(char playfield[PLAYFIELD_H][PLAYFIELD_W], int *score)
{
    int lines_cleared = 0;

    for (int row = PLAYFIELD_H - 1; row >= 0; --row)
    {
        bool full_line = true;
        for (int j = 0; j < PLAYFIELD_W; ++j)
        {
            if (playfield[row][j] == 0)
            {
                full_line = false;
                break;
            }
        }

        if (full_line)
        {
            ++lines_cleared;

            for (int k = row; k > 0; --k)
            {
                for (int j = 0; j < PLAYFIELD_W; ++j)
                {
                    playfield[k][j] = playfield[k - 1][j];
                }
            }

            for (int j = 0; j < PLAYFIELD_W; ++j)
            {
                playfield[0][j] = 0;
            }

            ++row;
        }
    }

    switch (lines_cleared)
    {
        case 1:
            *score += 40;
            return SINGLE_CLEAR_LINE;
        case 2:
            *score += 100;
            return DOUBLE_CLEAR_LINE;
        case 3:
            *score += 300;
            return TRIPLE_CLEAR_LINE;
        case 4:
            *score += 1200;
            return TETRIS_CLEAR_LINE;
        default:
            return NONE;
    }
}

void
add_garbage_lines(char playfield[PLAYFIELD_H][PLAYFIELD_W], int num_lines)
{
    for (int i = 0; i < num_lines; ++i)
    {
        for (int j = 0; j < PLAYFIELD_W; ++j)
        {
            playfield[0][j] = (j == rand() % PLAYFIELD_W) ? 0 : 1;
        }

        for (int k = 0; k < PLAYFIELD_H - 1; ++k)
        {
            for (int j = 0; j < PLAYFIELD_W; ++j)
            {
                playfield[k][j] = playfield[k + 1][j];
            }
        }
    }
}

void
resolve_user_input(const char playfield[PLAYFIELD_H][PLAYFIELD_W], 
        Tetromino* curr_tetromino,
        Command command)
{
    Tetromino backup = *curr_tetromino;

    if (command == NOP)
    {
        return;
    }

    if (command == MOVE_LEFT) 
    {
        curr_tetromino->x -= 1;
    }
    else if (command == MOVE_RIGHT) 
    {
        curr_tetromino->x += 1;
    }
    else if (command == MOVE_DOWN) 
    {
        curr_tetromino->y += 1;
    }
    else if (command == ROTATE_CW) 
    {
        curr_tetromino->rotation = (curr_tetromino->rotation + 1) % TETROMINO_ROTATION;
    }
    else if (command == ROTATE_CCW) 
    {
        curr_tetromino->rotation = (curr_tetromino->rotation - 1 + TETROMINO_ROTATION) % TETROMINO_ROTATION;
    }
    else if (command == HARD_DROP) 
    {
        // hard drop
        while (!detect_collision(curr_tetromino, playfield))
        { 
            backup = *curr_tetromino;
            curr_tetromino->y += 1;
        }

        backup.fall_elapsed = TETROMINO_DELAY;
        *curr_tetromino = backup;
        return;
    }

    if (detect_collision(curr_tetromino, playfield))
    {
        *curr_tetromino = backup;
    }
}

GameEvent
update_tetromino_position(const double deltatime,
        char playfield[PLAYFIELD_H][PLAYFIELD_W],
        Tetromino* curr_tetromino,
        int *score)
{
    GameEvent event = NONE;

    curr_tetromino->fall_elapsed += deltatime;
    if (curr_tetromino->fall_elapsed >= TETROMINO_DELAY)
    {
        curr_tetromino->y += 1;
        curr_tetromino->fall_elapsed = 0.0;

        if (detect_collision(curr_tetromino, playfield))
        {
            curr_tetromino->y -= 1;
            draw_tetromino(curr_tetromino, playfield);

            event = clear_lines(playfield, score);

            GameEvent spawn_event = spawn_tetromino(curr_tetromino, playfield);
            if (spawn_event != NONE)
            {
                event = spawn_event;
            }
        }
    }

    return event;
}

void
reset_state(PlayerState* state)
{
        memset(state->playfield, 0, sizeof(state->playfield[0][0]) * PLAYFIELD_W * PLAYFIELD_H);
        spawn_tetromino(&state->tetromino, state->playfield);
}
