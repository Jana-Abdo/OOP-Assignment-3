#include "DiamondGame.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <limits>

using namespace std;
using namespace bgf;

DiamondBoard::DiamondBoard() : Board<char>(5, 5, BLANK) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (abs(i - 2) + abs(j - 2) > 2) {
                board[i][j] = WALL;
            }
        }
    }
}
bool DiamondBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}
bool DiamondBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    board[x][y] = BLANK;
    n_moves--;
    return true;
}
bool DiamondBoard::line(char s, int r, int c, int dr, int dc, int len) const {
    for (int i = 0; i < len; i++) {
        int x = r + i * dr;
        int y = c + i * dc;
        if (!in_bounds(x, y) || board[x][y] != s) {
            return false;
        }
    }
    return true;
}
bool DiamondBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();
    int dr[] = { 0, 1, 1, 1 };
    int dc[] = { 1, 0, 1, -1 };
    bool has3[4] = { false };
    bool has4[4] = { false };
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            for (int d = 0; d < 4; d++) {
                if (line(s, i, j, dr[d], dc[d], 3))
                has3[d] = true;
                if (line(s, i, j, dr[d], dc[d], 4))
                has4[d] = true;
            }
        }
    }
for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
        if (i != j && has3[i] && has4[j]) {
            return true;
        }
    }
}
return false;
}
bool DiamondBoard::is_draw(const Player<char>& player) const {
    return n_moves == 13 && !is_win(player);
}
vector<Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
     vector<Move<char>> moves;
     for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == BLANK) {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}
unique_ptr<Board<char>> DiamondBoard::clone() const {
    return make_unique<DiamondBoard>(*this);
}
DiamondMinimaxPlayer::DiamondMinimaxPlayer(string name, char symbol): Player<char>(name, symbol, PlayerType::AI) {}
char DiamondMinimaxPlayer::opponent_symbol() const {
    if (symbol == 'X') {
         return 'O';
        }
        return 'X';
    }
int DiamondMinimaxPlayer::minimax(Board<char>& b, bool maximizing) {
    Player<char> me(name, symbol, PlayerType::AI);
    Player<char> opponent("Opponent", opponent_symbol(), PlayerType::HUMAN);
    if (b.is_win(me))
        return 1;
    if (b.is_win(opponent))
        return -1;
    if (b.is_draw(me))
        return 0;
    string key = "";
for (auto row : b.get_board_matrix()) {
    for (char c : row) {
        key += c;
    }
}
if (maximizing) { key += '1'; }

else { key += '0'; }
if (memo.count(key)) { return memo[key]; }
int best;
if (maximizing) {
    best = -2;
    vector<Move<char>> moves = b.get_valid_moves(symbol);
    for (auto m : moves) {
        b.update_board(m);
        int score = minimax(b, false);
        b.undo_move(m);
        best = max(best, score);
    }
}
else {
    best = 2;
    vector<Move<char>> moves = b.get_valid_moves(opponent_symbol());
    for (auto m : moves) {
        b.update_board(m);
        int score = minimax(b, true);
        b.undo_move(m);
        best = min(best, score);
    }
}

memo[key] = best;
return best;
}
optional<Move<char>> DiamondMinimaxPlayer::choose_move() {
    const Board<char>* b = get_board_ptr();
    if (b == nullptr) { return nullopt; }
    unique_ptr<Board<char>> temp = b->clone();
    if (temp == nullptr) {  return nullopt; }
    vector<Move<char>> moves = temp->get_valid_moves(symbol);
    int best = -2;
    optional<Move<char>> chosen = nullopt;
    for (auto m : moves) {
        temp->update_board(m);
        int score = minimax(*temp, false);
        temp->undo_move(m);
        if (score > best) {
             best = score;
             chosen = m;
            }
        }
return chosen;
}
DiamondConsoleUI::DiamondConsoleUI() : ConsoleUI<char>(3) {}
array<shared_ptr<Player<char>>, 2> DiamondConsoleUI::setup_players() {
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
            players[i] = make_shared<Player<char>>(
                name, symbol, PlayerType::HUMAN
            );
        }
        else if (choice == 2) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }
        else {
            players[i] = make_shared<DiamondMinimaxPlayer>(name, symbol);
        }
    }
return players;
}
optional<Move<char>> DiamondConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << ")";
    cout << " Enter x and y (0 to 4): ";
    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers from 0 to 4: ";
    }
    return Move<char>(x, y, player.get_symbol());
}
void play_diamond() {
    auto ui = make_shared<DiamondConsoleUI>();
    auto board = make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
