#include "server_functions.h"

void log_message(log_level_t level, char* mes, ...){
    time_t now;
    time(&now);

    struct tm* local_time = localtime(&now);

    char buf_time[SIZE_LOG_BUFFER];
    strftime(buf_time, SIZE_LOG_BUFFER, "%d-%m-%Y %H:%M:%S", local_time);

    char *buf_level;
    switch (level){
        case LOG_INFO:  buf_level = "INFO"; break;
        case LOG_ERROR: buf_level = "ERROR"; break;
        default: buf_level = "UNKNOWN"; break;
    }

    printf("[%s][%s] ", buf_time, buf_level);

    va_list args;
    va_start(args, mes);
    vfprintf(stdout, mes, args);
    va_end(args);

    printf("\n");

}

int create_server_socket(){
    int sockfd;
    struct addrinfo hints, *res, *p;
    int yes = 1, rv;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if ((rv = getaddrinfo(NULL, PORT, &hints, &res)) < 0){
        log_message(LOG_ERROR, "getaddrinfo - %s", strerror(rv));
        return -1;
    }

    // try create socket
    for (p = res; p != NULL; p = p->ai_next){
        if ((sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) == -1){
            log_message(LOG_ERROR, "socket");
            continue;
        }

        if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes) == -1){
            log_message(LOG_ERROR, "setsockopt");
            close(sockfd);
            continue;
        }

        if (bind(sockfd, p->ai_addr, p->ai_addrlen) == -1){
            log_message(LOG_ERROR, "failed to bind");
            close(sockfd);
            continue;
        }

        if (listen(sockfd, BACKLOG) == -1){
            log_message(LOG_ERROR, "listen");
            close(sockfd);
            continue;
        }

        break;
    }

    if (p == NULL){
        log_message(LOG_ERROR, "socket failed to create");
        return -1;
    }

    freeaddrinfo(res);
    return sockfd;
}

int handle_player_move(Game *game, int *player_sockets, int player_s){
    char player_move[SIZE_OF_PLAYER_MESSAGE];
    size_t read_byte = recv(player_s, &player_move, SIZE_OF_PLAYER_MESSAGE, 0);
    
    if (read_byte < 1){
        log_message(LOG_ERROR, "failed to read message");
        return 1;
    }

    // check
    if (!check_input(&player_move[0])){
        log_message(LOG_ERROR, "incorrect move");
        return 2;
    }

    // take only first symbol
    int move = player_move[0] - '0' - 1;
    if (game->board[move / WIDTH][move % WIDTH] != EMPTY){
        log_message(LOG_ERROR, "this cell already is occupied");
        return 3;
    }

    // update game
    game->board[move / WIDTH][move % WIDTH] = game->cur_sym;
    game->cur_player = (game->cur_player + 1) % 2;
    game->cur_sym = game->symbols[game->cur_player];
    game->count_moves++;

    draw(game, player_sockets);

    // game the end
    if (check_win(game)){
        if (game->winner == N) {
            char mes[32] = "friendship won!!! :))";
            send_mes_to_players(player_sockets, mes, sizeof mes);
        } else {
            char *format = "winner is %c >:) ";
            char buf[32];
            int len = snprintf(buf, sizeof buf, format, game->winner);
            send_mes_to_players(player_sockets, buf, len);
        }

        char mes[32] = "\ndo you want play again?[y/n] ";
        send_mes_to_players(player_sockets, mes, sizeof mes);
    }    

    return 0;
}

void handle_player_message(Game *game, int player_s){
    // ask players about next game
    char player_mes[SIZE_OF_PLAYER_MESSAGE];
    recv(player_s, &player_mes, SIZE_OF_PLAYER_MESSAGE, 0);

    if (player_mes[0] == 'y' || player_mes[0] == 'Y') game->vodes_for_the_new_game++;
    game->vodes++;
}

void send_mes_to_players(int *player_sockets, char const *message, size_t size){
    for (int p = 0; p < NEED_PLAYERS; p++){
        send(player_sockets[p], message, size, 0);
    }
}

void handle_new_connection(int sockfd, fd_set *master, int *max_sock, int *player_sockets, int *count_players){
    int newfd;
    struct sockaddr addr;
    socklen_t addrlen = sizeof addr;

    // create the new socket
    if ((newfd = accept(sockfd, &addr, &addrlen)) == -1){
        log_message(LOG_ERROR, "failed to accept new connection");
        return;
    }

    // read address
    char buf[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &((struct sockaddr_in*)&addr)->sin_addr, buf, INET_ADDRSTRLEN);

    FD_SET(newfd, master);
    *max_sock = (*max_sock > newfd) ? *max_sock : newfd;
    player_sockets[(*count_players)++] = newfd;

    log_message(LOG_INFO, "new connection from %s", buf);
}

void close_server(int sockfd, int *player_sockets, fd_set *master, fd_set *players_fds, int mod){
    // closing everething
    close(player_sockets[0]);
    close(player_sockets[1]);
    close(sockfd);

    FD_ZERO(master);
    FD_ZERO(players_fds);

    exit(mod);
}

void start_game(Game *game, int *player_sockets){
    // choose first player
    srand(time(NULL));

    game->cur_player = rand() % NEED_PLAYERS;
    game->cur_sym = X;
    game->symbols[game->cur_player] = X;
    game->symbols[(game->cur_player + 1) % 2] = O;

    game->winner = EMPTY;
    game->count_moves = 0;
    game->count_moves = 0;

    game->vodes = 0;
    game->vodes_for_the_new_game = 0;

    init_board(game);
    draw(game, player_sockets);

    log_message(LOG_INFO, "game has started");
}

void game_loop(fd_set *players_fds, fd_set *master, int max_sock, int sockfd, int *player_sockets, Game *game){
    for (;;){
        // process sockets
        *players_fds = *master;
        if (select(max_sock+1, players_fds, NULL, NULL, NULL) == -1){
            log_message(LOG_ERROR, "select");
            close_server(sockfd, player_sockets, master, players_fds, EXIT_FAILURE);
        }

        for (int s = 0; s <= max_sock; s++){
            if (FD_ISSET(s, players_fds)){
                if (game->winner != EMPTY){ // game the end
                    handle_player_message(game, s);
                } else if (player_sockets[game->cur_player] == s){ // game continue
                    if (handle_player_move(game, player_sockets, s) == 1) close_server(sockfd, player_sockets, master, players_fds, EXIT_FAILURE);
                    break;
                }
            }
        }

        // the players have already voted
        if (game->vodes == 2) return;
    }
}