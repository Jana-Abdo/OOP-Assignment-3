#include "wordgame.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <limits>
#include <random>
#include <unordered_set>
using namespace std;
using namespace bgf;

unordered_set<string> dictionary;
void load_dictionary()
 {
    if (!dictionary.empty())
        return;

    ifstream file("dic.txt");

    if (!file.is_open()) 
    {
        cout << "Error: dic.txt was not found!\n";
        return;
    }

    string word;

    while (file >> word) 
    {
        transform(word.begin(), word.end(), word.begin(),
            [](unsigned char c)
             {
                return toupper(c);
            });

        if (word.length() == 3 && all_of(word.begin(), word.end(), [](unsigned char c)
                 {
                    return isalpha(c);
                }))
                 {

            dictionary.insert(word);
        }
    }

    file.close();
}

bool check_word(const vector<vector<char>>& board)
 {
    for (int i = 0; i < 3; i++) 
    {
        string word = "";

        for (int j = 0; j < 3; j++) 
        {
            word += board[i][j];
        }
        if (dictionary.count(word))
            return true;
    }
    
    for (int j = 0; j < 3; j++)
     {
        string word = "";

        for (int i = 0; i < 3; i++) 
        {
            word += board[i][j];
        }

        if (dictionary.count(word))
            return true;
    }

    string word1 = "";
    string word2 = "";

    for (int i = 0; i < 3; i++) 
    {
        word1 += board[i][i];
        word2 += board[i][2 - i];
    }

    if (dictionary.count(word1))
        return true;

    if (dictionary.count(word2))
        return true;

    return false;
}

wordboard::wordboard()
    : Board<char>(3, 3, ' '), last_player_symbol('B')
     {
    load_dictionary();
   }
bool wordboard::update_board(const Move<char>& move) 
{

    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != ' ')
        return false;

    if (!isalpha(static_cast<unsigned char>(letter)))
        return false;

    board[x][y] = toupper(static_cast<unsigned char>(letter));

    if (last_player_symbol == 'A')
        last_player_symbol = 'B';
    else
        last_player_symbol = 'A';

    n_moves++;
    return true;
}
bool wordboard::is_win(const Player<char>& player) const 
{
    if (player.get_symbol() != last_player_symbol)
        return false;
    return check_word(board);
}

bool wordboard::is_draw(const Player<char>& player) const
 {
    return n_moves == 9 && !check_word(board);
}
vector<Move<char>> wordboard::get_valid_moves(char symbol) const 
{
    vector<Move<char>> moves;

    for (int i = 0; i < 3; i++)
     {

        for (int j = 0; j < 3; j++)
         {

            if (board[i][j] == ' ')
             {

                for (char letter = 'A'; letter <= 'Z'; letter++)
                 {

                    moves.push_back(Move<char>(i, j, letter));
                }
            }
        }
    }

    return moves;
}

wordsmartai::wordsmartai(string name, char symbol)

    : Player<char>(name, symbol, PlayerType::AI) 
    {

    }

optional<Move<char>> wordsmartai::choose_move()

 {
    const Board<char>* current = get_board_ptr();

    if (!current)
        return nullopt;

    auto current_board = current->get_board_matrix();

    for (int i = 0; i < 3; i++)
     {

        for (int j = 0; j < 3; j++) 
        {

            if (current_board[i][j] == ' ')
             {

                for (char letter = 'A'; letter <= 'Z'; letter++)
                 {

                    auto temp = current_board;

                    temp[i][j] = letter;

                    if (check_word(temp))
                     {

                        return Move<char>(i, j, letter);
                    }
                }
            }
        }
    }

    vector<Move<char>> moves = current->get_valid_moves(' ');

    if (moves.empty())
        return nullopt;

    static mt19937 rng(random_device{}());

    uniform_int_distribution<int> dist(0, moves.size() - 1);

    return moves[dist(rng)];
}
wordconsoleui::wordconsoleui()

    : ConsoleUI<char>(3)
     {
     }
array<shared_ptr<Player<char>>, 2> wordconsoleui::setup_players()
 {
    array<shared_ptr<Player<char>>, 2> players;

    char symbols[2] = { 'A', 'B' };

    for (int i = 0; i < 2; i++)
     {
        string label = (i == 0) ? "Player A" : "Player B";

        string name = prompt_player_name(label);

        PlayerType choice = prompt_player_type(label);

        if (choice == PlayerType::HUMAN)
         {
            players[i] = make_shared<Player<char>>( name, symbols[i], PlayerType::HUMAN);
        }
        else if (choice == PlayerType::RANDOM)
         {
            players[i] = make_shared<RandomPlayer<char>>( name, symbols[i]);
        }
        else {
            players[i] = make_shared<wordsmartai>( name, symbols[i]);
        }
    }

    return players;
}

optional<Move<char>> wordconsoleui::get_human_move( const Player<char>& player)
     {
    int x, y;
    char letter;
    cout << "\n" << player.get_name()
         << ", enter row, column and letter: ";

    while (!(cin >> x >> y >> letter) ||

     x < 0 || x > 2 || y < 0 || y > 2 || !isalpha(static_cast<unsigned char>(letter)))
            {

        cin.clear();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Enter row, column and letter: ";
    }

    letter = toupper(static_cast<unsigned char>(letter));

    return Move<char>(x, y, letter);
}

void play_word()
 {
    auto board = make_shared<wordboard>();

    auto ui = make_shared<wordconsoleui>();

    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);

    game.run();
}