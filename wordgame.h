#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <string>
#include <vector>
#include <optional>

class wordboard : public bgf::Board<char>
 {
private:
    char last_player_symbol;
public:
    wordboard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class wordsmartai : public bgf::Player<char>
 {
public:
    wordsmartai(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};
class wordconsoleui : public bgf::ConsoleUI<char>
 {
public:
    wordconsoleui();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};
void play_word();