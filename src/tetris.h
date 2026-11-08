#ifndef TETRIS_H
#define TETRIS_H

#include <stdbool.h>
#include <string.h>

#define PLAYFIELD_H 20
#define PLAYFIELD_W 10

#define TETROMINO_TYPE 7
#define TETROMINO_ROTATION 4
#define TETROMINO_H 4
#define TETROMINO_W 4
#define TETROMINO_DELAY 0.5
#define GET_SHAPE(type, rotation, i, j) (shape[type][rotation][i][j])
#define GET_BLOCK(tet, i, j) (shape[(tet)->type][(tet)->rotation][i][j])
#define PLAYER_NAME_LENGTH 16

typedef enum {
    NOP = 0,
    MOVE_LEFT,
    MOVE_RIGHT,
    MOVE_DOWN,
    ROTATE_CW,
    ROTATE_CCW,
    HARD_DROP
} Command;

typedef enum {
    GAME_OVER = 0,
    SINGLE_CLEAR_LINE,
    DOUBLE_CLEAR_LINE,
    TRIPLE_CLEAR_LINE,
    TETRIS_CLEAR_LINE,
    NONE
} GameEvent;

typedef struct {
    int x;
    int y;
    int type;
    int rotation;
    double fall_elapsed;
} Tetromino;

typedef struct {
    char name[PLAYER_NAME_LENGTH];
    int score;
    int next_piece_type;
    char playfield[PLAYFIELD_H][PLAYFIELD_W];
    Tetromino tetromino;
    GameEvent event;
} PlayerState;

extern const char shape[TETROMINO_TYPE][TETROMINO_ROTATION][TETROMINO_H][TETROMINO_W];

void serialize_player_state_to_string(const PlayerState *state, char *string, size_t max_length);
void deserialize_string_to_player_state(const char *string, PlayerState *state);
void print_player_state(const PlayerState *state);

void draw_tetromino(const Tetromino* curr_tetromino, char playfield[PLAYFIELD_H][PLAYFIELD_W]);
bool detect_collision(const Tetromino* curr_tetromino, const char playfield[PLAYFIELD_H][PLAYFIELD_W]);

GameEvent update_tetromino_position(const double deltatime, char playfield[PLAYFIELD_H][PLAYFIELD_W], Tetromino* curr_tetromino, int* score);
GameEvent clear_lines(char playfield[PLAYFIELD_H][PLAYFIELD_W], int *score);
GameEvent spawn_tetromino(Tetromino* curr_tetromino, const char playfield[PLAYFIELD_H][PLAYFIELD_W]);
void add_garbage_lines(char playfield[PLAYFIELD_H][PLAYFIELD_W], int num_lines);
void resolve_user_input(const char playfield[PLAYFIELD_H][PLAYFIELD_W], Tetromino* curr_tetromino, Command command); // Added semicolon
void reset_state(PlayerState* state);

#endif
