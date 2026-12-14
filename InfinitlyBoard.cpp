#include"InfinitlyBoard.h"



  
     InfinitlyBoard::InfinitlyBoard(): bgf::Board<char>(3, 3, ' ') {
        // Initialize the board with blank spaces
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                board[i][j] = ' ';
            }
        }
    }
    bool InfinitlyBoard::is_winning_move(const bgf::Move<char>& move, const bgf::Player<char>& player) 
    const {
        // Create a temporary board to simulate the move
        InfinitlyBoard temp_board = *this;
       if (!temp_board.update_board(move)) {
            return false;
        }
        return temp_board.is_win(player);
    }
       bool InfinitlyBoard::update_board(const bgf::Move<char>& move)
      
       {
        int x = move.get_x();
        int y = move.get_y();
        char symbol = move.get_symbol();
          
        if (x < 0 || x >= 3 || y < 0 || y >= 3) {
                return false; // Out of bounds
            }
            if (board[x][y] != ' ') {
                return false; // Cell already occupied
            }
            board[x][y] = symbol;
            movehistory.push_back(bgf::Move<char>(x, y, symbol));
            movecounter++;
            if (movecounter ==7) {
               
            int old_x = movehistory.front().get_x();
            int old_y = movehistory.front().get_y();
            board[old_x][old_y] = ' ';
            movehistory.erase(movehistory.begin());
                movecounter--;
            }
            return true;
        }

        bool InfinitlyBoard::is_win(const bgf::Player<char>& player) 
        const  {
            char  symbol = player.get_symbol(); // Get the player's symbol
            // Check rows and columns
            for (int i = 0; i < 3; ++i) {
                if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
                    (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
                    return true;
                }
            }
            // Check diagonals
            if ((board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
                (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)) {
                return true;
            }
            return false;
        }

        bool InfinitlyBoard::is_draw(const bgf::Player<char>& player) const  {
            return false; // In this game, a draw is not possible since the board can be reset
        }

        std::vector<bgf::Move<char>> InfinitlyBoard::get_valid_moves(char symbol) const {
            std::vector<bgf::Move<char>> valid_moves;
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    if (board[i][j] == ' ') {
                        valid_moves.push_back(bgf::Move<char>(i, j, symbol));
                    }
                }
            }
            return valid_moves;
        
        }
        std::vector<std::vector<char>> InfinitlyBoard::get_display_matrix() const  {
            
           
            return board; // Return the current state of the board
        }
   
        XOAIPlayer::XOAIPlayer(std::string name, char symbol) : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
        }

        std::optional<bgf::Move<char>> XOAIPlayer::choose_move() 
         {
            const bgf::Board<char>* board = this->get_board_ptr();
            if (!board) return std::nullopt;
            const InfinitlyBoard* infinitly_board = dynamic_cast<const InfinitlyBoard*>(board);
            if (!infinitly_board) return std::nullopt;
            std::vector<bgf::Move<char>> valid_moves = board->get_valid_moves(this->symbol);
            if (valid_moves.empty()) return std::nullopt;
            else
            {
                
                for (const auto& move : valid_moves) {
                    if (infinitly_board->is_winning_move(move, *this)) {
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
    
  
    void InfinitlyUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const  {
        
        std::cout << "\n    ";
            for (int j = 0; j < 3; ++j)
                std::cout << std::setw(cell_width + 1) << j;
            std::cout << "\n   " << std::string((cell_width + 2) * 3, '-') << "\n";

            for (int i = 0; i < 3; ++i) {
                std::cout << std::setw(2) << i << " |";
                for (int j = 0; j < 3; ++j)
                    std::cout << std::setw(cell_width) << matrix[i][j] << " |";
                std::cout << "\n   " << std::string((cell_width + 2) * 3, '-') << "\n";
            }
            std::cout << std::endl;
    }
    void  InfinitlyUI::display_message(const std::string& message) 
     {
        std::cout << message << "\n";
    }
    
     
     std::array<std::shared_ptr<bgf::Player<char>>, 2>  InfinitlyUI::setup_players() 
      {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XOAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
    
};


    std::optional<bgf::Move<char>>  InfinitlyUI ::get_human_move(const bgf::Player<char>& player) 
    {
        int x, y;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
        std::cin >> x >> y;
       if (std::cin.fail() || x < 0 || x >= 3 || y < 0 || y >= 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter valid row and column indices.\n";
            return std::nullopt;
        }
     
        return bgf::Move<char>(x, y, player.get_symbol());
     }

     void play_infinite_tic_tac_toe() {
  std::shared_ptr<InfinitlyBoard> board = std::make_shared<InfinitlyBoard>();
  std::shared_ptr<InfinitlyUI> ui = std::make_shared<InfinitlyUI>();
  std::array<std::shared_ptr<bgf::Player<char>>, 2> players
    = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
  }

 
