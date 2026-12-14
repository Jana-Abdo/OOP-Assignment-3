#pragma once
#include "BoardGame_Framework.h"   
#include <string>

using namespace std;
using namespace bgf;

class MisereBoard : public Board<char> {
private:
    bool has_line(char s) const;

public:
    static const char BLANK = ' ';
    MisereBoard();
    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
    unique_ptr<Board<char>> clone() const override;
};
class MisereMinimaxPlayer : public Player<char> {
private:
    char opponent_symbol() const;
    int minimax(Board<char>& b, int depth, bool maximizing);

public:
    MisereMinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};
class MisereConsoleUI : public ConsoleUI<char> {
public:
    MisereConsoleUI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
void play_Misere();