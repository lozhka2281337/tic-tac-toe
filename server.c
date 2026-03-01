#include "server_functions.h"

int main(){
    int sockfd;
    int max_sock, player_sockets[2];
    fd_set master, players_fds;

    if ((sockfd = create_server_socket()) == -1) return -1;
    log_message(LOG_INFO, "server is waiting 2 players...");

    max_sock = sockfd;

    FD_ZERO(&master);
    FD_ZERO(&players_fds);
    FD_SET(sockfd, &master);

    int count_players = 0;
 
    Game game;

    // search players
    while (count_players < NEED_PLAYERS){
        players_fds = master;
        if (select(max_sock+1, &players_fds, NULL, NULL, NULL) == -1){
            log_message(LOG_ERROR, "select");
            close_server(sockfd, player_sockets, &master, &players_fds, EXIT_FAILURE);
            break;
        }

        for (int s = 0; s <= max_sock; s++){
            if (FD_ISSET(s, &players_fds)){
                if (s == sockfd){
                    // new player
                    handle_new_connection(sockfd, &master, &max_sock, player_sockets, &count_players);
                }
            }
        }
    }

    // start game
    do {
        start_game(&game, player_sockets);
        game_loop(&players_fds, &master, max_sock, sockfd, player_sockets, &game);
    } while (game.vodes_for_the_new_game == 2);
    
    // the end
    send_mes_to_players(player_sockets, BYE_BYE, sizeof BYE_BYE);
    close_server(sockfd, player_sockets, &master, &players_fds, EXIT_SUCCESS);

    return 0;
}