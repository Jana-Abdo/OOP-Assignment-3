#ifndef INFINITEXO_H
#define INFINITEXO_H

#include "BoardGame_Framework.h"

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include <array>
#include <iomanip>
#include <limits>
#include <random>

// ================= InfinitlyBoard =================

class InfinitlyBoard : public bgf::Board<char>
{
private:
    std::vector<bgf::Move<char>> movehistory;
    int movecounter = 0;

public:
    InfinitlyBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    std::vector<std::vector<char>> get_display_matrix() const override;

    bool is_winning_move(
        const bgf::Move<char>& move,
        const bgf::Player<char>& player
    ) const;
};

// ================= XOAIPlayer =================

class XOAIPlayer : public bgf::Player<char>
{
public:
    XOAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

// ================= InfinitlyUI =================

class InfinitlyUI : public bgf::ConsoleUI<char>
{
public:
    void display_board_matrix(
        const std::vector<std::vector<char>>& matrix
    ) const override;

    void display_message(const std::string& message) override;

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override;
};
void play_infinite_tic_tac_toe();

#endif



