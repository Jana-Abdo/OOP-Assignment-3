#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>


class FourInARow_Board :public bgf :: Board<char>{
    public:
    FourInARow_Board();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

};


class FourInARow_UI : public bgf::ConsoleUI<char>{
    public:
    FourInARow_UI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class FourInARow_MinimaxPlayer : public bgf::Player<char> {
    private:
    static constexpr int MAX_DEPTH = 5;
    char opponent_symbol() const;
    int evaluate(const bgf::Board<char>& b) const;
    int minimax(bgf::Board<char>& sim, int depth, int alpha, int beta, bool maximizing,
                const bgf::Player<char>& me, const bgf::Player<char>& opp) const;
    public:
    FourInARow_MinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

void play_Four_in_a_row();


