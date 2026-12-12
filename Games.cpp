#include "DiamondGame.h"
#include "MisereGame.h"
#include <iostream>

using namespace std;
using namespace bgf;

int main() {

    int choice;

    cout << "1. Misere Tic Tac Toe\n";
    cout << "2. Diamond Tic-Tac-Toe\n";
    cout << "> ";
    cin >> choice;

    if (choice == 1) {

        auto board = make_shared<MisereBoard>();
        auto ui = make_shared<MisereConsoleUI>();

        GameEngine<char> game(board, ui->setup_players(), ui);
        game.run();
    }
    else {

        auto board = make_shared<DiamondBoard>();
        auto ui = make_shared<DiamondConsoleUI>();

        GameEngine<char> game(board, ui->setup_players(), ui);
        game.run();
    }

    return 0;
}