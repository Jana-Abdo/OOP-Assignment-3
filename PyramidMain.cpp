#include"Pyramid Tic-Tac-Toe.h"
int main(){
  std::shared_ptr<PyramidTicTacToeBoard> board = std::make_shared<PyramidTicTacToeBoard>();
  std::shared_ptr<PyramidTicTacToeUI> ui = std::make_shared
<PyramidTicTacToeUI>();
  std::array<std::shared_ptr<bgf::Player<char>>, 2> players
    = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();



    return 0;





}