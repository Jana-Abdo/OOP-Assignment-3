#include"Pyramid Tic-Tac-Toe.h"
PyramidTicTacToeBoard::PyramidTicTacToeBoard() : Board(3, 5, ' ') {
    // Initialize the board with spaces
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            board[i][j] = ' ';
        }
    }
}
bool PyramidTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ' || (x == 0 && (y==0 ||y ==1 || y == 3 || y == 4)) || (x == 1 && (y ==0 || y ==4))) {
        return false; // Invalid move
    }

    board[x][y] = symbol;
    n_moves++;
    return true;
}
bool PyramidTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    
     if(board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) return true;
     if(board[0][2] == symbol && board[1][3] == symbol && board[2][4] == symbol) return true;
     if(board[0][2] == symbol && board[1][2] == symbol && board[2][2] == symbol) return true;
     if(board[1][1] == symbol && board[1][2] == symbol && board[1][3] == symbol) return true;
     if((board[2][0] == symbol && board[2][1] == symbol && board[2][2] == symbol)||
     (board[2][0] == symbol && board[2][1] == symbol && board[2][3] == symbol)||
     (board[2][0] == symbol && board[2][1] == symbol && board[2][4] == symbol)||
     (board[2][0] == symbol && board[2][2] == symbol && board[2][3] == symbol)||
     (board[2][0] == symbol && board[2][2] == symbol && board[2][4] == symbol)||
     (board[2][0] == symbol && board[2][3] == symbol && board[2][4] == symbol)||
     (board[2][1] == symbol && board[2][2] == symbol && board[2][3] == symbol)||
     (board[2][1] == symbol && board[2][2] == symbol && board[2][4] == symbol)||
     (board[2][1] == symbol && board[2][3] == symbol && board[2][4] == symbol)||
     (board[2][2] == symbol && board[2][3] == symbol && board[2][4] == symbol))
    {
        return true;
    }
    
        return false;
    }
  bool PyramidTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= 9 && !is_win(player);
  }
  std::vector<bgf::Move<char>> PyramidTicTacToeBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == ' ' && !((i == 0 && (j==0 ||j ==1 || j == 3 || j == 4)) || (i == 1 && (j ==0 || j ==4)))) {
                valid_moves.emplace_back(i, j, symbol);
            }
        }
    }
    return valid_moves;
}
std::vector<std::vector<char>> PyramidTicTacToeBoard::get_display_matrix() const {
    return board;
}
bool PyramidTicTacToeBoard::is_winning_move(const bgf::Move<char>& move, const bgf::Player<char>& player) const {
    PyramidTicTacToeBoard temp_board = *this; 
    temp_board.update_board(move); 
    return temp_board.is_win(player); 
}

    PyramidTicTacToeAIPlayer::PyramidTicTacToeAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
        {
    }
  std::optional<bgf::Move<char>> PyramidTicTacToeAIPlayer::choose_move() 
         {
            const bgf::Board<char>* board = this->get_board_ptr();
            if (!board) return std::nullopt;
            const PyramidTicTacToeBoard* pyramid_board = dynamic_cast<const PyramidTicTacToeBoard*>(board);
            if (!pyramid_board) return std::nullopt;
            std::vector<bgf::Move<char>> valid_moves = board->get_valid_moves(this->symbol);
            if (valid_moves.empty()) return std::nullopt;
            else
            {
                
                for (const auto& move : valid_moves) {
                    if (pyramid_board->is_winning_move(move, *this)) {
                        return move; // Return the winning move
                    }
                    
                }
                // If no winning move, return a random valid move
                std::random_device rd;
                std::mt19937 gen(rd());
                std::uniform_int_distribution<> dis(0,static_cast<int>(valid_moves.size()) - 1);
                return valid_moves[dis(gen)];
            }
         };
         void PyramidTicTacToeUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
            
           std::cout<<" \n";
           std::cout << "          0   ";
           std::cout<<matrix[0][2];
           std::cout<<"\n";
           std::cout << "      1   ";
          for(int j=1;j<=3;++j) {
          std::cout<<matrix[1][j];
          if(j<3)
          {
            std::cout<<" | ";
          }
        }
        std::cout<<"\n";
       std::cout << "  2   ";
          for(int j=0;j<5;++j) {
            std::cout<<matrix[2][j];
            if(j<4)
            std::cout<<" | ";
          }
          std::cout<<"\n";
           std::cout<<"      0   1   2   3   4\n";
        }
         

    void PyramidTicTacToeUI::display_message(const std::string& message) {
        std::cout << message << "\n";
    }
    std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidTicTacToeUI::setup_players() {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        for (int i = 0; i < 2; ++i) {
            std::string label = (i == 0) ? "Player x" : "Player o";
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);
            char symbol = (i == 0) ? 'X' : 'O';
            if (type == bgf::PlayerType::HUMAN) {
                players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
            } else {
                players[i] = std::make_shared<PyramidTicTacToeAIPlayer>(name, symbol);
            }
        }
        return players;
    }
    std::optional<bgf::Move<char>> PyramidTicTacToeUI::get_human_move(const bgf::Player<char>& player) {
        int x, y;
        std::cout << player.get_name() << "'s turn (" << player.get_symbol() << "). Enter row and column (e.g., 0 2): ";
        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(x, y, player.get_symbol());
    }

  void play_pyramid_tic_tac_toe() {
  std::shared_ptr<PyramidTicTacToeBoard> board = std::make_shared<PyramidTicTacToeBoard>();
  std::shared_ptr<PyramidTicTacToeUI> ui = std::make_shared
<PyramidTicTacToeUI>();
  std::array<std::shared_ptr<bgf::Player<char>>, 2> players
    = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
  }

    
