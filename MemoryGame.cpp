#include "MemoryGame.h"
#include <iostream>

using namespace std;
using namespace bgf;
MemoryBoard::MemoryBoard() : Board<char>(3, 3, ' ') {}
bool MemoryBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != ' ') {
         return false;
    }
    else {
         board[x][y] = move.get_symbol();
          n_moves++;
          return true;
          }
        }
bool MemoryBoard::is_win(const Player<char>& player) const {
     char s = player.get_symbol();
     for (int i = 0; i < 3; i++) {
         if (board[i][0] == s && board[i][1] == s && board[i][2] == s)
            return true;
         if (board[0][i] == s && board[1][i] == s && board[2][i] == s)
            return true;
         }
         if (board[0][0] == s && board[1][1] == s && board[2][2] == s)
          return true;
         if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
          return true;
         return false;
        }
bool MemoryBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}
vector<Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
     vector<Move<char>> moves;
     for (int i = 0; i < 3; i++) {
         for (int j = 0; j < 3; j++) {
             if (board[i][j] == ' ') {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}
vector<vector<char>> MemoryBoard::get_display_matrix() const {
    vector<vector<char>> shown = board;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (shown[i][j] != ' ') {
                shown[i][j] = '#';
            }
        }
    }
    return shown;
}
MemoryConsoleUI::MemoryConsoleUI() : ConsoleUI<char>(3) {
}
array<shared_ptr<Player<char>>, 2> MemoryConsoleUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    char symbols[2] = {'X', 'O'};
    for (int i = 0; i < 2; i++) {
        string label = (i == 0) ? "Player X" : "Player O";
        string name = prompt_player_name(label);
        int choice;
        cout << "Choose " << label << " type:\n";
        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cin >> choice;
        while (choice < 1 || choice > 2) {
            cout << "Invalid choice. Enter 1 or 2: ";
            cin >> choice;
        }
        if (choice == 1) {
            players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
        else {
             players[i] = make_shared<RandomPlayer<char>>( name, symbols[i]);
            }
        }
        return players;
    }
optional<Move<char>> MemoryConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " " << player.get_symbol() << " , enter row and column (0 to 2): ";
    cin >> x >> y;
    while (x < 0 || x > 2 || y < 0 || y > 2) {
        cout << "Invalid input. Enter numbers between 0 and 2: ";
        cin >> x >> y;
    }
    return Move<char>(x, y, player.get_symbol());
}
void play_memory() {
    auto ui = make_shared<MemoryConsoleUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
    cout << "Final board:\n";
    ui->display_board_matrix(board->get_board_matrix());
}
