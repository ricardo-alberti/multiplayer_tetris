#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define PLAYFIELD_H 20
#define PLAYFIELD_W 10

#define TETROMINO_TYPE 7
#define TETROMINO_ROTATION 4
#define TETROMINO_H 4
#define TETROMINO_W 4
#define TETROMINO_DELAY 0.5
#define GET_SHAPE(type, rotation, i, j) (shape[type][rotation][i][j])
#define GET_BLOCK(tet, i, j) (shape[(tet)->type][(tet)->rotation][i][j])

typedef struct {
        int x;
        int y;
        int type;
        int rotation;
        double fall_elapsed;
} Tetromino;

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

bool
spawn_tetromino(Tetromino* curr_tetromino, const char playfield[PLAYFIELD_H][PLAYFIELD_W])
{
    curr_tetromino->y = 0;
    curr_tetromino->x = 3;
    curr_tetromino->type = (curr_tetromino->type + 1) % TETROMINO_TYPE;
    curr_tetromino->rotation = 0;

    if (detect_collision(curr_tetromino, playfield))
    {
        return false;
    }

    return true;
}

void
clear_lines(const Tetromino* curr_tetromino, char playfield[PLAYFIELD_H][PLAYFIELD_W])
{
    for (int i = 0; i < TETROMINO_H; ++i)
    {
        int row = i + curr_tetromino->y;
        if (row >= 0 && row < PLAYFIELD_H)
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
            }
        }
    }
}

bool
update_tetromino_position(const double deltatime,
        char playfield[PLAYFIELD_H][PLAYFIELD_W],
        Tetromino* curr_tetromino)
{
    // tetromino fall
    curr_tetromino->fall_elapsed += deltatime;
    if (curr_tetromino->fall_elapsed >= TETROMINO_DELAY)
    {
        curr_tetromino->y += 1;
        curr_tetromino->fall_elapsed = 0.0;

        if (detect_collision(curr_tetromino, playfield))
        {
            curr_tetromino->y -= 1;
            draw_tetromino(curr_tetromino, playfield);
            clear_lines(curr_tetromino, playfield);
            return spawn_tetromino(curr_tetromino, playfield);
        }
    }

    return true;
}

void
resolve_user_input(const char playfield[PLAYFIELD_H][PLAYFIELD_W], 
        Tetromino* curr_tetromino)
{
    char input;

    if (read(STDIN_FILENO, &input, 1) <= 0)
    {
        return;
    }

    Tetromino backup = *curr_tetromino;

    switch (input) {
        case 'a':
            curr_tetromino->x -= 1;
            break;
        case 'd':
            curr_tetromino->x += 1;
            break;
        case 's':
            curr_tetromino->y += 1;
            break;
        case 'w':
            curr_tetromino->rotation = (curr_tetromino->rotation + 1) % TETROMINO_ROTATION;
            break;
        case 'e':
            curr_tetromino->rotation = (curr_tetromino->rotation - 1 + TETROMINO_ROTATION) % TETROMINO_ROTATION;
            break;
        case ' ':
            // hard drop
            while (!detect_collision(curr_tetromino, playfield))
            { 
                backup = *curr_tetromino;
                curr_tetromino->y += 1;
            }

            backup.fall_elapsed = TETROMINO_DELAY;
            *curr_tetromino = backup;
            return;
        default:
            break;
    }

    if (detect_collision(curr_tetromino, playfield))
    {
        *curr_tetromino = backup;
    }
}

int
main()
{
    Tetromino tetromino = { 0 };
    char playfield[PLAYFIELD_H][PLAYFIELD_W] = { 0 };
    spawn_tetromino(&tetromino, playfield);

    struct timespec last_time, current_time;
    double deltatime = 0.0;

    // set user input to non-blocking mode
    struct termios oldt, newt;
    timespec_get(&last_time, TIME_UTC);
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK); 

    for (;;)
    {
        timespec_get(&current_time, TIME_UTC);

        double seconds = (double)(current_time.tv_sec - last_time.tv_sec);
        double nanoseconds = (double)(current_time.tv_nsec - last_time.tv_nsec);
        
        deltatime = seconds + nanoseconds * 1e-9;
        last_time = current_time;

        if (!update_tetromino_position(deltatime, playfield, &tetromino))
        {
            printf("Game Over!\n");
            break;
        }

        resolve_user_input(playfield, &tetromino);
        print_playfield(playfield, &tetromino);

        usleep(16000); 
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return 0;
}
