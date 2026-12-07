#include "InfinitlyBoard.h"

int main(){
      std::shared_ptr<InfinitlyBoard> board = std::make_shared<InfinitlyBoard>();
    std::shared_ptr<InfinitlyUI> ui = std::make_shared<InfinitlyUI>();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players
        = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);

      game.run();









    return 0;
}
