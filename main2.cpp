#include"Tic-Tac-Toe4.h"
int main() {
    std::shared_ptr<TicTacToe4Board> board = std::make_shared<TicTacToe4Board>();
    std::shared_ptr<TicTacToe4UI> ui = std::make_shared<TicTacToe4UI>();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);

    game.run();

    return 0;
}