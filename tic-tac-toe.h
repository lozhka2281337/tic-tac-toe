#ifndef TIC_TAC_TOE_FUNC_H
#define TIC_TAC_TOE_FUNC_H

#include <stddef.h>

// server macros
#define SIZE_LOG_BUFFER 256
#define SIZE_LOG_DRAW_BOARD 256
#define MAX_SIZE_OF_MESSAGE 256
#define SIZE_OF_PLAYER_MESSAGE 128
#define PORT "8888"
#define BACKLOG 2
#define NEED_PLAYERS 2

// game macros
#define WIDTH 3
#define X 'X'
#define O 'O'
#define N 'N'
#define EMPTY ' '
#define CLEAR_SCREEN "\033[2J"
#define CUR_PLAYER_MESSAGE "your move: " 
#define OTHER_PLAYER_MESSAGE "wait move other player, pls :)\n"
#define BYE_BYE "bye-bye\n" 

typedef enum log_level_t{
    LOG_INFO,
    LOG_ERROR
} log_level_t;

typedef struct Game{
    // winner symbol
    char winner;
    int count_moves;
    char board[WIDTH][WIDTH];
    char symbols[2];

    char cur_sym;
    int cur_player;

    int vodes;
    int vodes_for_the_new_game;
} Game;

int check_input(const char *line);
void init_board(Game *game);
void draw(Game *game, int *player_sockets);
int check_win(Game *game);

#endif