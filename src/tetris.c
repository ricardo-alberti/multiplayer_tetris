#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "tetris.h"

void
serialize_player_state_to_string(const PlayerState *state, char *string, size_t max_length)
{
    if (state == NULL || string == NULL || max_length == 0)
    {
        return;
    }

    string[0] = '\0';

    int n = snprintf(string, max_length, "%s %d %d %d %d %d %d %d ",
            state->name,
            state->score,
            state->piece_idx,
            (int)state->event,
            state->tetromino.x,
            state->tetromino.y,
            state->tetromino.type,
            state->tetromino.rotation);

    if (n < 0 || (size_t)n >= max_length)
    {
        string[max_length - 1] = '\0';
        return;
    }

    size_t offset = (size_t)n;

    for (int i = 0; i < PLAYFIELD_H; i++)
    {
        for (int j = 0; j < PLAYFIELD_W; j++)
        {
            if (offset + 1 >= max_length)
            {
                string[max_length - 1] = '\0';
                return;
            }

            unsigned char cell = (unsigned char)state->playfield[i][j];
            char ch = (cell > 0 && cell <= 9) ? (char)('0' + cell) : '0';

            string[offset++] = ch;
        }
    }

    string[offset] = '\0';
}

void
deserialize_string_to_player_state(const char *string, PlayerState *state)
{
    if (state == NULL)
    {
        return;
    }

    if (string == NULL || string[0] == '\0')
    {
        memset(state, 0, sizeof(PlayerState));
        return;
    }

    PlayerState parsed;
    memset(&parsed, 0, sizeof(parsed));

    int temp_event = 0;
    char name_fmt[32];
    snprintf(name_fmt, sizeof(name_fmt), "%%%zu[^ ]", sizeof(parsed.name) - 1);

    char fmt[96];
    snprintf(fmt, sizeof(fmt), "%s %%d %%d %%d %%d %%d %%d %%d", name_fmt);

    int matched = sscanf(string, fmt,
            parsed.name,
            &parsed.score,
            &parsed.piece_idx,
            &temp_event,
            &parsed.tetromino.x,
            &parsed.tetromino.y,
            &parsed.tetromino.type,
            &parsed.tetromino.rotation);

    if (matched < 8)
    {
        memset(state, 0, sizeof(PlayerState));
        return;
    }

    parsed.event = (GameEvent)temp_event;

    const char *cursor = string;
    int tokens_seen = 0;
    while (*cursor != '\0' && tokens_seen < 8)
    {
        while (*cursor != '\0' && isspace((unsigned char)*cursor))
        {
            cursor++;
        }
        if (*cursor == '\0')
        {
            break;
        }
        while (*cursor != '\0' && !isspace((unsigned char)*cursor))
        {
            cursor++;
        }
        tokens_seen++;
    }

    while (*cursor != '\0' && isspace((unsigned char)*cursor))
    {
        cursor++;
    }

    size_t grid_len = strlen(cursor);
    size_t expected_cells = (size_t)PLAYFIELD_H * (size_t)PLAYFIELD_W;

    for (size_t idx = 0; idx < expected_cells; idx++)
    {
        int row = (int)(idx / (size_t)PLAYFIELD_W);
        int col = (int)(idx % (size_t)PLAYFIELD_W);

        if (idx < grid_len && cursor[idx] >= '0' && cursor[idx] <= '9')
        {
            parsed.playfield[row][col] = (char)(cursor[idx] - '0');
        }
        else
        {
            parsed.playfield[row][col] = 0;
        }
    }

    *state = parsed;
}

static void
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

static bool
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
spawn_tetromino(int* piece_idx, Tetromino* curr_tetromino, const char playfield[PLAYFIELD_H][PLAYFIELD_W])
{
    curr_tetromino->y = 0;
    curr_tetromino->x = 3;
    curr_tetromino->rotation = 0;

    if (detect_collision(curr_tetromino, playfield))
    {
        return GAME_OVER;
    }

    *piece_idx = (*piece_idx + 1) % TETROMINO_TYPE;
    return NONE;
}

static GameEvent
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
add_garbage_lines(char playfield[PLAYFIELD_H][PLAYFIELD_W], GameEvent event)
{
    int num_lines = 0;

    switch (event)
    {
        case SINGLE_CLEAR_LINE: num_lines = 1; break;
        case DOUBLE_CLEAR_LINE: num_lines = 2; break;
        case TRIPLE_CLEAR_LINE: num_lines = 3; break;
        case TETRIS_CLEAR_LINE: num_lines = 4; break;
        default: return;
    }

    if (num_lines > PLAYFIELD_H) num_lines = PLAYFIELD_H;

    for (int i = 0; i < num_lines; ++i)
    {
        for (int k = 0; k < PLAYFIELD_H - 1; ++k)
        {
            for (int j = 0; j < PLAYFIELD_W; ++j)
            {
                playfield[k][j] = playfield[k + 1][j];
            }
        }

        int hole = rand() % PLAYFIELD_W;
        for (int j = 0; j < PLAYFIELD_W; ++j)
        {
            playfield[PLAYFIELD_H - 1][j] = (j == hole) ? 0 : 1;
        }
    }

    event = NONE;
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
update_tetromino_position(int* piece_idx,
        const double deltatime,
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
        event = PIECE_FALL;

        if (detect_collision(curr_tetromino, playfield))
        {
            curr_tetromino->y -= 1;
            draw_tetromino(curr_tetromino, playfield);

            event = clear_lines(playfield, score);

            GameEvent spawn_event = spawn_tetromino(piece_idx, curr_tetromino, playfield);
            if (spawn_event != NONE)
            {
                event = spawn_event;
            }
        }
    }

    return event;
}

inline void
reset_state(PlayerState* state)
{
    *state = (PlayerState) {.event = NONE };
}

/*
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
*/

/*
static void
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
*/
