#pragma once
#include"BoardGame_Framework.h"


// ================= Pyramid TicTacToeBoard =================
class PyramidTicTacToeBoard : public bgf::Board<char> {
public:
    PyramidTicTacToeBoard();
   bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
    bool is_winning_move(const bgf::Move<char>& move, const bgf::Player<char>& player) const;
    bool is_opponent_winning_move(const bgf::Move<char>& move, char opponent_symbol) const;
};


// =================  Pyramid TicTacToeAIPlayer =================
class PyramidTicTacToeAIPlayer : public bgf::Player<char> {
public:
    PyramidTicTacToeAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};



// =================  Pyramid TicTacToeUI  =================
class PyramidTicTacToeUI : public bgf::ConsoleUI<char> {
public:
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    void display_message(const std::string& message) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
 void play_pyramid_tic_tac_toe();
