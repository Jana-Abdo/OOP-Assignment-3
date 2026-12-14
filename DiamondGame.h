#pragma once
#include "BoardGame_Framework.h"  
#include <map>
#include <string>

using namespace std;
using namespace bgf;

class DiamondBoard : public Board<char> {
private:
    bool line(char s, int r, int c, int dr, int dc, int len) const;

public:
    static const char BLANK = ' ';
    static const char WALL = '#';
    DiamondBoard();
    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
    unique_ptr<Board<char>> clone() const override;
};
class DiamondMinimaxPlayer : public Player<char> {
private:
    map<string, int> memo;   
    char opponent_symbol() const;
    int minimax(Board<char>& b, bool maximizing);
public:
    DiamondMinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};
class DiamondConsoleUI : public ConsoleUI<char> {
public:
    DiamondConsoleUI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
void play_diamond();