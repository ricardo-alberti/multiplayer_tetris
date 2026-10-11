#ifndef TETRIS_H
#define TETRIS_H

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

typedef enum {
    NONE = 0,
    DOUBLE_CLEAR_LINE,
    TRIPLE_CLEAR_LINE,
    TETRIS_CLEAR_LINE,
    GAME_OVER
} GameEvent;

typedef enum {
    NOP = 0,
    MOVE_LEFT,
    MOVE_RIGHT,
    MOVE_DOWN,
    ROTATE_CW,
    ROTATE_CCW,
    HARD_DROP
} Command;

extern const char shape[TETROMINO_TYPE][TETROMINO_ROTATION][TETROMINO_H][TETROMINO_W];

void draw_tetromino(const Tetromino* curr_tetromino, char playfield[PLAYFIELD_H][PLAYFIELD_W]);
bool detect_collision(const Tetromino* curr_tetromino, const char playfield[PLAYFIELD_H][PLAYFIELD_W]);
void add_garbage_lines(char playfield[PLAYFIELD_H][PLAYFIELD_W], int num_lines);
void resolve_user_input(const char playfield[PLAYFIELD_H][PLAYFIELD_W], Tetromino* curr_tetromino, Command command); // Added semicolon
GameEvent spawn_tetromino(Tetromino* curr_tetromino, const char playfield[PLAYFIELD_H][PLAYFIELD_W]);
GameEvent clear_lines(const Tetromino* curr_tetromino, char playfield[PLAYFIELD_H][PLAYFIELD_W]);
GameEvent update_tetromino_position(const double deltatime, char playfield[PLAYFIELD_H][PLAYFIELD_W], Tetromino* curr_tetromino);

#endif
