#include "tic-tac-toe.h"
#include "server_functions.h"

#include <stdio.h>

int check_input(const char *line){
    // first letter of input line can be only 1-9
    char *check_line = "123456789";
    
    for (int i = 0; i < 9; i++) {
        if (check_line[i] == line[0]) return 1;
    }
    return 0;
}

void init_board(Game *game){
    for (int i = 0; i < WIDTH; i++){
        for (int j = 0; j < WIDTH; j++){
            game->board[i][j] = EMPTY;
        }
    }
}

void draw(Game *game, int *player_sockets){ 
    char line[SIZE_LOG_DRAW_BOARD];
    size_t ind = 0;

    for (int i = 0; i < WIDTH; i++){
        for (int j = 0; j < WIDTH; j++){
            line[ind++] = ' ';
            line[ind++] = game->board[i][j];
            
            if (j != WIDTH-1) {
                line[ind++] = ' ';
                line[ind++] = '|';
            }
        }
        if (i != WIDTH-1) {
            const char *separator = "\n --+---+--\n";

            for (int z = 0; separator[z] != '\0'; z++){
                line[ind++] = separator[z];
            }
        }
    }
    line[ind++] = '\n';
    line[ind] = '\0';

    // messages to players
    send_mes_to_players(player_sockets, CLEAR_SCREEN, 5);
    send_mes_to_players(player_sockets, line, ind);
    send(player_sockets[game->cur_player], CUR_PLAYER_MESSAGE, sizeof CUR_PLAYER_MESSAGE, 0);
    send(player_sockets[(game->cur_player + 1) % 2], OTHER_PLAYER_MESSAGE, sizeof OTHER_PLAYER_MESSAGE, 0);

    // log output of board
    printf("%s", line);
}

int check_win(Game *game){
    // horizontal
    for (int i = 0; i < WIDTH; i++){
       if ((game->board[i][0] == game->board[i][1]) && (game->board[i][1] == game->board[i][2])) {
            if (game->board[i][0] == EMPTY) continue;

            game->winner = game->board[i][0];
            return 1;
       }
    }

    // vertical
    for (int i = 0; i < WIDTH; i++){
       if ((game->board[0][i] == game->board[1][i]) && (game->board[1][i] == game->board[2][i])) {
            if (game->board[0][i] == EMPTY) continue;
        
            game->winner = game->board[0][i];
            return 1;
       }
    }

    // left diagonal
    if ((game->board[0][0] == game->board[1][1]) && (game->board[1][1] == game->board[2][2])){
        if (game->board[0][0] != EMPTY) {
            game->winner = game->board[0][0];
            return 1;
        }
    }

    // right diagonal
    if ((game->board[0][2] == game->board[1][1]) && (game->board[1][1] == game->board[2][0])){
        if (game->board[0][2] != EMPTY) {
            game->winner = game->board[0][2];
            return 1;
        }
    }

    // nobody won
    if (game->count_moves == WIDTH*WIDTH) {
        game->winner = N;
        return 1;
    }

    return 0;
}

