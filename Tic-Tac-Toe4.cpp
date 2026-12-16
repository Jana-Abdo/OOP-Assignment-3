#include"Tic-Tac-Toe4.h"
#include <cstdlib>

using namespace std;
using namespace bgf;

TicTacToe4Board :: TicTacToe4Board() :bgf :: Board<char>(4,4,' ')
{

 // Initialize the board with blank spaces
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                board[i][j] = ' ';
                if(i==0 &&(j==1||j==3)||i==3 &&(j==0||j==2))
                {
                    board[i][j] = 'X';
                }
                else if(i==0 && (j==0||j==2)||i==3 && (j==1||j==3))
                {
                    board[i][j] = 'O';
                }
            }
        }

    }
    bool TicTacToe4Board::update_board(const bgf::Move<char>& move) {
       int x = move.get_x();
        int y = move.get_y();
        int from_x = move.get_from_x().value_or(-1);
        int from_y = move.get_from_y().value_or(-1);
        char symbol = move.get_symbol();

        if (x < 0 || x >= 4 || y < 0 || y >= 4) {
                return false; // Out of bounds
            }
            if (board[x][y] != ' ') {
                return false; // Cell already occupied
            }
            if (from_x != -1 && from_y != -1) {
                // Check if the origin cell is valid and contains the correct symbol
                if (!in_bounds(from_x, from_y) || board[from_x][from_y] != symbol) {
                    return false; // Invalid origin
                }
                // Move the piece from the origin to the new position

            }
            if (!move.has_origin())
            {
                return false; // Every move in this game must say which piece is moved
            }
            if (std::abs(from_x - x) + std::abs(from_y - y) != 1)
            {
                return false; // Must move exactly one step up/down/left/right
            }
            board[from_x][from_y] = ' ';
            board[x][y] = symbol;
            n_moves++;
            return true;
        }
        bool TicTacToe4Board::is_win(const bgf::Player<char>& player) const {
            char  symbol = player.get_symbol(); // Get the player's symbol
            // Check rows and columns
            for (int i = 0; i < 4; ++i) {
                if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)||(board[i][1] == symbol && board[i][2] == symbol && board[i][3] == symbol)||

                    (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol )||(board[1][i] == symbol && board[2][i] == symbol && board[3][i] == symbol)) {
                    return true;
                }
            }
            // Check diagonals
            // every 3-cell diagonal on the 4x4 board (both directions)
            for (int i = 0; i < 2; ++i) {
                for (int j = 0; j < 2; ++j) {
                    if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol)
                        return true;
                    if (board[i][j + 2] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j] == symbol)
                        return true;
                }
            }
            return false;
        }
        bool TicTacToe4Board :: is_draw(const bgf::Player<char>& player) const {
            // A draw occurs when the board is full and there is no winner
            if ( get_valid_moves(player.get_symbol()).empty() && !is_win(player)) {
                return true;
            }
            return false;
        }
    std::vector<bgf::Move<char>> TicTacToe4Board::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> valid_moves;

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if(board[i][j]==symbol)
                {
                    // Check adjacent cells for valid moves
                    for (int dx = -1; dx <= 1; ++dx) {
                        for (int dy = -1; dy <= 1; ++dy) {
                            if (dx == 0 && dy == 0) continue; // Skip the current cell
                            if (dx != 0 && dy != 0) continue; // Skip the current cell
                            int new_x = i + dx;
                            int new_y = j + dy;
                            if (in_bounds(new_x, new_y) && board[new_x][new_y] == ' ') {
                                valid_moves.push_back(bgf::Move<char>(new_x, new_y, symbol, i, j));
                            }
                        }
                    }
                }
            }
        }
        return valid_moves;
    }
    std::vector<std::vector<char>> TicTacToe4Board::get_display_matrix() const {
        return board;
    }
    bool TicTacToe4Board::is_winning_move(const bgf::Move<char>& move, const bgf::Player<char>& player) const {
        // Temporarily update the board with the move
        TicTacToe4Board temp_board = *this;
        temp_board.update_board(move);
        if(!temp_board.in_bounds(move.get_x(), move.get_y())) {
            return false; // Move is out of bounds
        }
        return temp_board.is_win(player);
    }
TicTacToe4AIPlayer::TicTacToe4AIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}
    std::optional<bgf::Move<char>> TicTacToe4AIPlayer::choose_move() {
        const TicTacToe4Board* boardPtr = dynamic_cast<const TicTacToe4Board*>(get_board_ptr());
        if (!boardPtr) return std::nullopt;

        std::vector<bgf::Move<char>> valid_moves = boardPtr->get_valid_moves(get_symbol());
        if (valid_moves.empty()) return std::nullopt;

        // Check for winning moves
        for (const auto& move : valid_moves) {
            if (boardPtr->is_winning_move(move, *this)) {
                return move; // Return the winning move
            }
        }

        // If no winning move, pick a random valid move
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, static_cast<int>(valid_moves.size()) - 1);
        return valid_moves[dis(gen)];
    }
    void TicTacToe4UI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
        if (matrix.empty() || matrix[0].empty()) return;

        int rows = static_cast<int>(matrix.size());
        int cols = static_cast<int>(matrix[0].size());

        std::cout << "\n    ";
        for (int j = 0; j < cols; ++j)
            std::cout << std::setw(cell_width + 1) << j;
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

        for (int i = 0; i < rows; ++i) {
            std::cout << std::setw(2) << i << " |";
            for (int j = 0; j < cols; ++j)
                std::cout << std::setw(cell_width) << matrix[i][j] << " |";
            std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
        }
        std::cout << std::endl;
    }
    void TicTacToe4UI::display_message(const std::string& message) {
        std::cout << message << "\n";
    }
    std::array<std::shared_ptr<bgf::Player<char>>, 2> TicTacToe4UI::setup_players() {
       auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<TicTacToe4AIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
       return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> TicTacToe4UI::get_human_move(const bgf::Player<char>& player) {
  int x, y, from_x, from_y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), Enter source row,source column,destination row,destination column: ";
const TicTacToe4Board* board_ptr = dynamic_cast<const TicTacToe4Board*>(player.get_board_ptr());
   if (!board_ptr) return std::nullopt;
    while (true) {
         if (!(std::cin >>from_x >>from_y>>x>>y) || x < 0 || x >= 4  || y < 0 || y >= 4|| from_x < 0 || from_x >= 4 || from_y < 0 || from_y >= 4) {
                std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter four integers between 0 and 3: ";
        continue;
    }
        auto valid_moves = board_ptr->get_valid_moves(player.get_symbol());
       for(int i=0;i<valid_moves.size();i++)
       {
        if(valid_moves[i].get_x() == x && valid_moves[i].get_y() == y && valid_moves[i].get_from_x().value_or(-1) == from_x && valid_moves[i].get_from_y().value_or(-1) == from_y)
        {
            return bgf::Move<char>(x, y, player.get_symbol(), from_x, from_y);
        }
    }
    std::cout << "Invalid move. Please enter a valid move: ";
    }




}

void play_Tic_Tac_Toe4(){
    auto ui = make_shared<TicTacToe4UI>();
    auto board = make_shared<TicTacToe4Board>();
    auto players = ui->setup_players();
    GameEngine<char> game(board , players , ui);
    game.run();

    ui->display_board_matrix(board->get_board_matrix());
}
