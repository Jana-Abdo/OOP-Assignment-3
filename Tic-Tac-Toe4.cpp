#include"Tic-Tac-Toe4.h"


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

    if (!in_bounds(x, y) || board[x][y] != ' ')
        return false;

    if (!move.has_origin())
        return false;

    if (!in_bounds(from_x, from_y) || board[from_x][from_y] != symbol)
        return false;

    if (std::abs(from_x - x) + std::abs(from_y - y) != 1)
        return false;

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
for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
        if (board[i][j] == symbol &&
            board[i + 1][j + 1] == symbol &&
            board[i + 2][j + 2] == symbol)
            return true;

        if (board[i][j + 2] == symbol &&
            board[i + 1][j + 1] == symbol &&
            board[i + 2][j] == symbol)
            return true;
    }
}
return false;
}
        bool TicTacToe4Board :: is_draw(const bgf::Player<char>& player) const {
// A draw occurs when the current player has no valid moves and has not won.
            if ( get_valid_moves(player.get_symbol()).empty() && !is_win(player)) {
                return true;
            }
            return false;
        }
std::vector<bgf::Move<char>> TicTacToe4Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] == symbol) {
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (std::abs(dx) + std::abs(dy) != 1)
                            continue;

                        int new_x = i + dx;
                        int new_y = j + dy;

                        if (in_bounds(new_x, new_y) && board[new_x][new_y] == ' ') {
                            valid_moves.push_back(
                                bgf::Move<char>(new_x, new_y, symbol, i, j)
                            );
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
   bool TicTacToe4Board::is_winning_move( const bgf::Move<char>& move, const bgf::Player<char>& player) const {
    if (!in_bounds(move.get_x(), move.get_y()))
        return false;

    TicTacToe4Board temp_board = *this;

    if (!temp_board.update_board(move))
        return false;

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
        
std::optional<bgf::Move<char>> TicTacToe4UI::get_human_move(
    const bgf::Player<char>& player
) {
    int x, y, from_x, from_y;

    const TicTacToe4Board* board_ptr =
        dynamic_cast<const TicTacToe4Board*>(player.get_board_ptr());

    if (!board_ptr) return std::nullopt;

    while (true) {
        auto valid_moves =
            board_ptr->get_valid_moves(player.get_symbol());

        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), Enter source row, source column, destination row, destination column: ";

        if (!(std::cin >> from_x >> from_y >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            std::cout << "Invalid input. Try again.\n";
            continue;
        }

        for (const auto& move : valid_moves) {
            if (move.get_x() == x && move.get_y() == y &&
                move.get_from_x().value_or(-1) == from_x &&
                move.get_from_y().value_or(-1) == from_y) {
                return move;
            }
        }

        std::cout << "Invalid move. Try again.\n";
    }
}
  void play_tic_tac_toe() {
  std::shared_ptr<TicTacToe4Board> board = std::make_shared<TicTacToe4Board>();
  std::shared_ptr<TicTacToe4UI> ui = std::make_shared<TicTacToe4UI>();
  std::array<std::shared_ptr<bgf::Player<char>>, 2> players
    = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
  }
