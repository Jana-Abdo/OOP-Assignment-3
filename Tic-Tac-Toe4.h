#pragma once
#include"BoardGame_Framework.h"


// ================= TicTacToe4Board =================
class TicTacToe4Board : public bgf::Board<char> {
public:
    TicTacToe4Board();
   bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
    bool is_winning_move(const bgf::Move<char>& move, const bgf::Player<char>& player) const;
};


// =================  TicTacToe4AIPlayer =================
class TicTacToe4AIPlayer : public bgf::Player<char> {
public:
    TicTacToe4AIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};



// =================  TicTacToe4UI  =================
class TicTacToe4UI : public bgf::ConsoleUI<char> {
public:
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    void display_message(const std::string& message) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
  void play_tic_tac_toe() ;
