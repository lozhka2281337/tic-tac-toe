#ifndef SERVER_FUNC_H
#define SERVER_FUNC_H

#include <time.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h> 
#include <stddef.h>

#include "tic-tac-toe.h"

void log_message(log_level_t level, char* mes, ...);
int create_server_socket();
int handle_player_move(Game *game, int *player_sockets, int player_s);
void send_mes_to_players(int *player_sockets, char const *message, size_t size);
void handle_new_connection(int sockfd, fd_set *master, int *max_sock, int *player_sockets, int *count_players);
void close_server(int sockfd, int *player_sockets, fd_set *master, fd_set *players_fds, int mod);
void start_game(Game *game, int *player_sockets);
void game_loop(fd_set *players_fds, fd_set *master, int max_sock, int sockfd, int *player_sockets, Game *game);

#endif
