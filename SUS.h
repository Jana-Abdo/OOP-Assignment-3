#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>


class sus_Board :public bgf :: Board<char>{
    private:
    int score_u = 0, score_s = 0;
    int count_sus(int x , int y , char symbol) const ;

    public:
    int get_score_u() const ;
    int get_score_s() const ;

    sus_Board();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

};


class sus_UI : public bgf::ConsoleUI<char>{
    public:
    sus_UI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class sus_MinimaxPlayer : public bgf::Player<char> {
    private:
    char opponent_symbol() const;
    int minimax(sus_Board& sim, bool maximizing) const;
    public:
    sus_MinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

void play_SUS();


