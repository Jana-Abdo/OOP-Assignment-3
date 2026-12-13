#include "fivebyfive.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

fivebyfiveBoard::fivebyfiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}
bool fivebyfiveBoard::update_board(const bgf::Move<char>& move)
 {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) 
    {
        return false;
    }
    board[x][y] = sym;
    ++n_moves;

    return true;
}

bool fivebyfiveBoard::undo_move(const bgf::Move<char>& move) 
{

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) 
    {
        return false;
    }

    board[x][y] = BLANK;

    --n_moves;

    return true;
}

int fivebyfiveBoard::count_sequences(char symbol) const
 {
    int count = 0;
    
    for (int i = 0; i < 5; i++)
     {
        for (int j = 0; j < 3; j++) 
        {
            if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol) 
           {

                count++;
            }
        }
    }


    for (int i = 0; i < 3; i++) 
    {
        for (int j = 0; j < 5; j++) 
        {
            if (board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol) 
            {

                count++;
            }
        }
    }

    for (int i = 0; i < 3; i++)
     {
        for (int j = 0; j < 3; j++) 
        {
            if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol)
                 {

                count++;
            }
        }
    }

    for (int i = 0; i < 3; i++) 
    {
        for (int j = 2; j < 5; j++)
         {
            if (board[i][j] == symbol && board[i + 1][j - 1] == symbol && board[i + 2][j - 2] == symbol) 
                {

                count++;
            }
        }
    }

    return count;
}

bool fivebyfiveBoard::is_win(const bgf::Player<char>& player) const

{
    if (n_moves != 24) 
    {
        return false;
    }

    char s = player.get_symbol();

    char opponent = (s == 'X') ? 'O' : 'X';

    return count_sequences(s) > count_sequences(opponent);
}

bool fivebyfiveBoard::is_lose(const bgf::Player<char>& player) const 
{
    if (n_moves != 24)
     {
        return false;
    }

    char s = player.get_symbol();

    char opponent = (s == 'X') ? 'O' : 'X';

    return count_sequences(s) < count_sequences(opponent);
}

bool fivebyfiveBoard::is_draw(const bgf::Player<char>& player) const
 {

    if (n_moves != 24) 
    {
        return false;
    }

    return count_sequences('X') == count_sequences('O');
}

std::unique_ptr<bgf::Board<char>> fivebyfiveBoard::clone() const
 {
    return std::make_unique<fivebyfiveBoard>(*this);
}
std::vector<bgf::Move<char>> fivebyfiveBoard::get_valid_moves( char symbol) const
 {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < 5; i++)
     {

        for (int j = 0; j < 5; j++) 
        {

            if (board[i][j] == BLANK) 
            {

                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

SmartAI::SmartAI(std::string name, char symbol)
    : bgf::Player<char>( std::move(name), symbol,bgf::PlayerType::AI )
     {
     }

char SmartAI::opponent_symbol() const
 {

    return (this->symbol == 'X') ? 'O' : 'X';
}

int SmartAI::evaluate_board( const bgf::Board<char>& sim_board) const
 {

    int score = 0;

    char opponent = opponent_symbol();

    auto evaluate_sequence = [&]( int x1, int y1,  int x2, int y2, int x3, int y3)
     
    {
        int ai_count = 0;
        int opponent_count = 0;

        char cells[3] =
         {
            sim_board.get_cell(x1, y1), sim_board.get_cell(x2, y2), sim_board.get_cell(x3, y3)
         };

        for (char cell : cells)
         {

            if (cell == this->symbol)
             {
                ai_count++;
             }
            else if (cell == opponent)
             {
                opponent_count++;
             }
        }

        if (opponent_count == 0)
         {

            if (ai_count == 1)
                score += 2;

            else if (ai_count == 2)
                score += 12;

            else if (ai_count == 3)
                score += 1000;
        }

        if (ai_count == 0)
         {

            if (opponent_count == 1)
                score -= 2;

            else if (opponent_count == 2)
                score -= 12;

            else if (opponent_count == 3)
                score -= 1000;
        }
    };

    for (int i = 0; i < 5; i++)
     {
        for (int j = 0; j < 3; j++) 
        {
            evaluate_sequence(i, j, i, j + 1,i, j + 2);
        }
    }


    
    for (int i = 0; i < 3; i++) 
    {
        for (int j = 0; j < 5; j++)
         {

         evaluate_sequence( i, j, i + 1, j,  i + 2, j );
        }
    }

    for (int i = 0; i < 3; i++) 
    {

        for (int j = 0; j < 3; j++) 
        {

            evaluate_sequence(  i, j, i + 1, j + 1,i + 2, j + 2 );
        }
    }

    for (int i = 0; i < 3; i++) 
    {

        for (int j = 2; j < 5; j++) 
        {

            evaluate_sequence( i, j,  i + 1, j - 1, i + 2, j - 2 );
        }
    }

    return score;
}

int SmartAI::minimax( bgf::Board<char>& sim_board, int depth, bool is_maximizing,int alpha,int beta) const
 {
    char opponent = opponent_symbol();

    if (sim_board.get_n_moves() == 24 || depth == 0) 
    {
        return evaluate_board(sim_board);
    }

    if (is_maximizing) 
    {
        int best_score = std::numeric_limits<int>::min();

        auto moves = sim_board.get_valid_moves(this->symbol);

        for (const auto& move : moves)
         {
            sim_board.update_board(move);

            int score = minimax( sim_board, depth - 1, false,alpha,beta );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);

            alpha = std::max(alpha, best_score);

            if (beta <= alpha)
             {
                break;
            }
        }

        return best_score;
    }

    else
     {

        int best_score = std::numeric_limits<int>::max();

        auto moves = sim_board.get_valid_moves(opponent);

        for (const auto& move : moves)
         {

            sim_board.update_board(move);

            int score = minimax( sim_board, depth - 1, true, alpha, beta );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);

            beta = std::min(beta, best_score);

            if (beta <= alpha) 
            {
                break;
            }
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>> SmartAI::choose_move()
 {
    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board)
     {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();

    if (!sim_board) 
    {
        return std::nullopt;
    }

    auto candidates = sim_board->get_valid_moves(this->symbol);

    if (candidates.empty())
     {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move = std::nullopt;

    int depth = std::min(3, 25 - board->get_n_moves());

    for (const auto& move : candidates) 
    {

        sim_board->update_board(move);

        int score = minimax(
            *sim_board,
            depth - 1,
            false,
            std::numeric_limits<int>::min(),
            std::numeric_limits<int>::max()
        );

        sim_board->undo_move(move);

        if (score > best_score)
         {

            best_score = score;

            best_move = move;
        }
    }

    return best_move;
}

fivebyfiveConsoleUI::fivebyfiveConsoleUI()
    : bgf::ConsoleUI<char>(3) 
    {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
fivebyfiveConsoleUI::setup_players()
 {
    auto create_player = [this]( const std::string& label,  char symbol) -> std::shared_ptr<bgf::Player<char>> 
    {
        std::string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);

        switch (type) 
        {

        case bgf::PlayerType::RANDOM:

            return std::make_shared<bgf::RandomPlayer<char>>(  name,  symbol );

        case bgf::PlayerType::AI:

            return std::make_shared<SmartAI>( name, symbol);

        case bgf::PlayerType::HUMAN:

        default:

            return std::make_shared<bgf::Player<char>>(  name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return
     {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
fivebyfiveConsoleUI::get_human_move( const bgf::Player<char>& player) 
{
    int x, y;
    std::cout << "\n"
        << player.get_name()
        << " ("
        << player.get_symbol()
        << "), enter row and column (0 to 4): ";

    while (
        !(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4)
         {

        std::cin.clear();

        std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y,player.get_symbol());
}

void play_fivebyfive()
 {
    auto ui = std::make_shared<fivebyfiveConsoleUI>();

    auto board = std::make_shared<fivebyfiveBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game( board, players, ui );

    game.run();

    std::cout << "\nFinal board:\n";

    ui->display_board_matrix( board->get_board_matrix());

    std::cout << "\nX sequences: " << board->count_sequences('X');

    std::cout << "\nO sequences: " << board->count_sequences('O') << "\n";
}