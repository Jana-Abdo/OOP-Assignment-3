#include "MisereGame.h"
#include <iostream>
#include <algorithm>
#include <limits>

using namespace std;
using namespace bgf;
MisereBoard::MisereBoard() : Board<char>(3, 3, BLANK) {}
bool MisereBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}
bool MisereBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    board[x][y] = BLANK;
    n_moves--;
     return true;
    }
bool MisereBoard::has_line(char s) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) { return true; }
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) { return true; }
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) { return true; }
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {return true; }
    return false;
}
bool MisereBoard::is_win(const Player<char>& player) const {
    return false;
}
bool MisereBoard::is_lose(const Player<char>& player) const {
    return has_line(player.get_symbol());
}
bool MisereBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}
vector<Move<char>> MisereBoard::get_valid_moves(char symbol) const {
     vector<Move<char>> moves;
     for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
return moves;
}
unique_ptr<Board<char>> MisereBoard::clone() const {
    return make_unique<MisereBoard>(*this);
}
MisereMinimaxPlayer::MisereMinimaxPlayer(string name, char symbol): Player<char>(name, symbol, PlayerType::AI) {}
char MisereMinimaxPlayer::opponent_symbol() const {
     if (symbol == 'X') { return 'O'; }
     return 'X';
    }
int MisereMinimaxPlayer::minimax(Board<char>& b, int depth, bool maximizing) {
    Player<char> me(name, symbol, PlayerType::AI);
    Player<char> opponent("Opponent", opponent_symbol(), PlayerType::HUMAN);
    if (b.is_lose(me)) { return depth - 10; }
    if (b.is_lose(opponent)) { return 10 - depth; }
    if (b.is_draw(me)) {  return 0; }
    int best;
    if (maximizing) {
        best = -100;
        vector<Move<char>> moves = b.get_valid_moves(symbol);
        for (auto m : moves) {
            b.update_board(m);
            int score = minimax(b, depth + 1, false);
            b.undo_move(m);
            best = max(best, score);
        }
    }
    else {
        best = 100;
        vector<Move<char>> moves = b.get_valid_moves(opponent_symbol());
        for (auto m : moves) {
            b.update_board(m);
            int score = minimax(b, depth + 1, true);
            b.undo_move(m);
            best = min(best, score);
        }
    }
return best;
}
optional<Move<char>> MisereMinimaxPlayer::choose_move() {
    const Board<char>* b = get_board_ptr();
    if (b == nullptr) { return nullopt; }
    unique_ptr<Board<char>> temp = b->clone();
    if (temp == nullptr) { return nullopt; }
    vector<Move<char>> moves = temp->get_valid_moves(symbol);
    int best = -100;
    optional<Move<char>> chosen = nullopt;
for (auto m : moves) {
    temp->update_board(m);
    int score = minimax(*temp, 0, false);
    temp->undo_move(m);
    if (score > best) {
         best = score;
         chosen = m;
        }
    }
return chosen;
}
MisereConsoleUI::MisereConsoleUI() : ConsoleUI<char>(3) {}
array<shared_ptr<Player<char>>, 2> MisereConsoleUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    for (int i = 0; i < 2; i++) {
        string name;
        int choice;
        char symbol = (i == 0) ? 'X' : 'O';
        cout << "Enter Player " << symbol << " name: ";
        getline(cin >> ws, name);
        cout << "Choose player type:\n";
        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cout << "3. Smart AI\n";
        while (!(cin >> choice) || choice < 1 || choice > 3) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter 1, 2 or 3: ";
        }
        if (choice == 1) {
            players[i] = make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
        else if (choice == 2) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }
        else {
            players[i] = make_shared<MisereMinimaxPlayer>(name, symbol);
        }
    }
return players;
}
optional<Move<char>> MisereConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << ")"; cout << " Enter x and y (0 to 2): ";
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers from 0 to 2: ";
    }
return Move<char>(x, y, player.get_symbol());
}
void play_Misere() {
    auto ui = make_shared<MisereConsoleUI>();
    auto board = make_shared<MisereBoard>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
