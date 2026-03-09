#include <bits/stdc++.h>
using namespace std;

/*

implementation of the tic-tac-toe in C++ without using sockets

*/

#define WIDTH 3
#define X 'X'
#define O 'O'
#define N 'N'
#define EMPTY ' '

typedef struct Game{
    // can be X or O
    char winner;
    int count_moves;
    char board[WIDTH][WIDTH];
} Game;

// print board
void draw(Game& game){
    for (int i = 0; i < WIDTH; i++){
        for (int j = 0; j < WIDTH; j++){
            cout << " " << game.board[i][j];
            if (j != WIDTH-1) cout << " |";
        }
        if (i != WIDTH-1) cout << "\n --+---+--\n";
    }
    cout << "\n";
}

void init_board(Game& game){
    for (int i = 0; i < WIDTH; i++){
        for (int j = 0; j < WIDTH; j++){
            game.board[i][j] = EMPTY;
        }
    }
}

int check_win(Game& game){
    // horizontal
    for (int i = 0; i < WIDTH; i++){
       if ((game.board[i][0] == game.board[i][1]) && (game.board[i][1] == game.board[i][2])) {
            if (game.board[i][0] == EMPTY) continue;

            game.winner = game.board[i][0];
            return 1;
       }
    }

    // vertical
    for (int i = 0; i < WIDTH; i++){
       if ((game.board[0][i] == game.board[1][i]) && (game.board[1][i] == game.board[2][i])) {
            if (game.board[0][i] == EMPTY) continue;
        
            game.winner = game.board[0][i];
            return 1;
       }
    }

    // left diagonal
    if ((game.board[0][0] == game.board[1][1]) && (game.board[1][1] == game.board[2][2])){
        if (game.board[0][0] != EMPTY) {
            game.winner = game.board[0][0];
            return 1;
        }
    }

    // right diagonal
    if ((game.board[0][2] == game.board[1][1]) && (game.board[1][1] == game.board[2][0])){
        if (game.board[0][2] != EMPTY) {
            game.winner = game.board[0][2];
            return 1;
        }
    }

    // nobody won
    if (game.count_moves == WIDTH*WIDTH) {
        game.winner = N;
        return 1;
    }

    return 0;
}

int check_input(string line){
    string check_line = "123456789";

    return (check_line.find(line) != string::npos) && (line.size() == 1);
}

void game_loop(Game& game){
    int tic = 1;
    char sym = X;
    game.winner = EMPTY;
    game.count_moves = 0;

    cout << "\033[2J";
    init_board(game);
    draw(game);
    cout << "enter X move (1-9): ";

    while (!check_win(game)){
        string inp_line;
        cin >> inp_line;

        if (!check_input(inp_line)){
            cout << "incorrect input\n";
            continue;
        }

        int move = stoi(inp_line);

        move--;
        if (game.board[move/WIDTH][move%WIDTH] == EMPTY){
            game.board[move/WIDTH][move%WIDTH] = sym;
            tic = 1 - tic;
            sym = (tic) ? X : O;

            cout << "\033[2J";
            draw(game);
            cout << "enter " << sym << " move: ";

            game.count_moves++;
        } else {    
            cout << "cell is already occupied\n";
        }
    }
}

int main(){
    string resp = "yes";
    Game game;

    while (resp[0] == 'Y' || resp[0] == 'y'){
        game_loop(game);

        if (game.winner == N) cout << "\nfriendship won!!! :))";
        else cout << "you are winner " << game.winner << " >:) ";

        cout << "\ndo you want play again?[y/n] ";
        cin >> resp;
    }

    cout << "\nbye bye\n";
    
    return 0;
}