#include "numerical-game.h"
#include <iostream>
#include <limits>

using namespace std;

using namespace bgf;

NumericalBoard::NumericalBoard() : Board<int>(3, 3, 0)
 {


}

bool NumericalBoard::update_board(const Move<int>& move) 
{
    int x = move.get_x();

    int y = move.get_y();

    int num = move.get_symbol();


    if (!in_bounds(x, y) || board[x][y] != 0)
     {
        return false;
     }

    if (num < 1 || num > 9)
     {
        return false;
     }

    if (n_moves % 2 == 0 && num % 2 == 0)
     {
        return false;
     }

    if (n_moves % 2 == 1 && num % 2 != 0) 
    {
        return false;
    }

    for (int i = 0; i < 3; i++)
     {
        for (int j = 0; j < 3; j++) 
        {
            if (board[i][j] == num) 
            {
                return false;
            }
        }
    }

    board[x][y] = num;
    n_moves++;

    return true;
}

bool NumericalBoard::is_win(const Player<int>& player) const
 {

    for (int i = 0; i < 3; i++)
     {

        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0) 
        {
            if (board[i][0] + board[i][1] + board[i][2] == 15) 
            {
                return true;
            }
        }

        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0)
         {
            if (board[0][i] + board[1][i] + board[2][i] == 15) 
            {
                return true;
            }
        }
     }

    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0)
    
    {
        if (board[0][0] + board[1][1] + board[2][2] == 15)
        
        {
            return true;
        }
    }

    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0) 
    
    {
        if (board[0][2] + board[1][1] + board[2][0] == 15)

         {
            return true;
         }
    }

    return false;
}

bool NumericalBoard::is_draw(const Player<int>& player) const

 {
    return n_moves == 9 && !is_win(player);
 }

vector<Move<int>> NumericalBoard::get_valid_moves(int symbol) const
 {

    vector<Move<int>> moves;

    for (int i = 0; i < 3; i++) 

    {
        for (int j = 0; j < 3; j++)

         {

            if (board[i][j] == 0)

             {

                for (int num = 1; num <= 9; num++)

                 {

                    if (symbol == 1 && num % 2 != 0)

                     {
                        bool used = false;

                        for (int x = 0; x < 3; x++)
                         {
                            for (int y = 0; y < 3; y++)
                             {
                                if (board[x][y] == num)
                                 {
                                    used = true;
                                }
                             }
                        }

                        if (!used)
                         {
                            moves.push_back(Move<int>(i, j, num));
                        }
                     }

                    if (symbol == 2 && num % 2 == 0)

                     {
                        bool used = false;

                        for (int x = 0; x < 3; x++)

                         {
                            for (int y = 0; y < 3; y++)

                             {
                                if (board[x][y] == num) 
                                {
                                    used = true;
                                }
                             }
                        }

                        if (!used)

                         {
                            moves.push_back(Move<int>(i, j, num));
                        }
                    }
                }
            }
        }
    }

    return moves;
}

NumericalConsoleUI::NumericalConsoleUI() : ConsoleUI<int>(3)
 {

}

array<shared_ptr<Player<int>>, 2> NumericalConsoleUI::setup_players()
 {

    array<shared_ptr<Player<int>>, 2> players;

    int symbols[2] = { 1, 2 };

    for (int i = 0; i < 2; i++)
     {

        string label = (i == 0) ? "Player 1 (Odd)" : "Player 2 (Even)";

        string name = prompt_player_name(label);


        int choice;

        cout << "Choose " << label << " type:\n";
        cout << "1. Human\n";
        cout << "2. Random Computer\n";

        while (!(cin >> choice) || choice < 1 || choice > 2) 
        {
            cout << "Invalid choice. Enter 1 or 2: ";

        
            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (choice == 1)
         {
            players[i] = make_shared<Player<int>>(name, symbols[i], PlayerType::HUMAN);
         }
        else
         {
            players[i] = make_shared<RandomPlayer<int>>(name, symbols[i]);
         }
    }

    return players;
}

optional<Move<int>> NumericalConsoleUI::get_human_move(const Player<int>& player)
 {

    int x, y, num;

    cout << "\n" << player.get_name();

    if (player.get_symbol() == 1)
     {
        cout << " (Odd numbers)";
     }
    else
     {
        cout << " (Even numbers)";
     }

    cout << ", enter row, column and number: ";

    while (!(cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2)
     {
        cout << "Invalid input. Enter row, column and number again: ";

        cin.clear();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
     }

    return Move<int>(x, y, num);
}

void play_numerical()
 {

    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<NumericalBoard>();

    auto players = ui->setup_players();

    GameEngine<int> game(board, players, ui);

    game.run();

    cout << "Final board:\n";

    ui->display_board_matrix(board->get_board_matrix());
}