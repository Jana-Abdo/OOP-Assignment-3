#include "Four-in-a-row.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

// ==========================Board======================
FourInARow_Board :: FourInARow_Board() : Board<char> (6 , 7 ,' '){}

bool FourInARow_Board :: update_board(const Move<char>&move){
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (y < 0 || y > 6){return false;}
    for (int x = 5 ; x >= 0 ; x--){
        if ((board[x][y] == ' ')) {
            board[x][y] = symbol;
            ++n_moves;
             return true;
        }
            
    }
    return false;
    
    
}
bool FourInARow_Board::is_win(const Player<char>&player) const {
    char s = player.get_symbol();
    
    for (int row = 0 ;row < 6; ++row){
        for (int column = 0 ; column < 7 ; ++column){
            if ((column <= 3 && board[row][column] == s && board[row][column+1] == s && board[row][column+2] == s && board[row][column+3] == s)
            || (row <= 2 && board[row][column] == s && board[row+1][column] == s && board[row+2][column] == s && board[row+3][column] == s)
            || (row <= 2 && column <= 3 && board[row][column] == s && board[row+1][column+1] == s && board[row+2][column+2] == s && board[row+3][column+3] == s)
            || (row >= 3 && column <= 3 && board[row][column] == s && board[row-1][column+1] == s && board[row-2][column+2] == s && board[row-3][column+3] == s) ){
            return true;
            }
        }
    }
    return false;
}
    

bool FourInARow_Board :: is_draw(const Player<char>&player) const {
    if(n_moves == rows * columns && !is_win(player)){return true;}
    return false;
}

vector<Move<char>> FourInARow_Board :: get_valid_moves(char symbol) const {
    vector<Move<char>> ValidMoves;
    for (int i = 0 ; i < 7 ; i++){
        if (board[0][i] == ' '){
            ValidMoves.push_back(Move<char>(0 , i , symbol));

            }
        }
    
    return ValidMoves;
}

unique_ptr<Board<char>> FourInARow_Board::clone() const {
    return make_unique<FourInARow_Board>(*this);  
}

bool FourInARow_Board::undo_move(const Move<char>& move) {
    int y = move.get_y();
    if (y < 0 || y >= columns) return false;
    for (int x = 0; x < rows; ++x) {             
        if (board[x][y] != ' ') {                
            board[x][y] = ' ';
            --n_moves;
            return true;
        }
    }
    return false;                                  
}

//========================UI===========================
FourInARow_UI::FourInARow_UI():ConsoleUI<char>(3){}

optional<Move<char>> FourInARow_UI :: get_human_move(const Player<char>& player){
    int y;
    cout<<"\n"<< player.get_name() <<" [ "<< player.get_symbol() <<" ] "<< "Enter column number (0 to 6):"<<"\n";
    while (!(cin >> y) || y < 0 || y > 6){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Invalid input . PLEASE Enter an integer number from 0 to 6: ";
    }
    Move<char> move = Move<char>(0 , y , player.get_symbol());
    return move;
}

array<shared_ptr<Player<char>>,2> FourInARow_UI :: setup_players(){
    array<shared_ptr<Player<char>> , 2 > players;

    char symbols[2] = {'X', 'O'};
    string label;
    for (int i = 0 ; i < 2 ; i++){
        if(i == 0){
            label = "Player 'X' ";
        }
        else{
            label = "Player 'O' ";
        }
        string player_name = prompt_player_name(label);

        int UserChoice;

        cout<< "Choose player type:\n";
        cout<<"1) Human player\n";
        cout<<"2) Random Computer\n";
        cout<<"3) Smart AI\n";

        while (!(cin >> UserChoice ) || UserChoice < 1 || UserChoice > 3){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Invalid input . PLEASE Enter an integer number from 1 to 3: ";
        }

        if(UserChoice == 1){
        players[i] = make_shared<Player<char>>(player_name , symbols[i] , PlayerType::HUMAN);
     }
        else if (UserChoice == 2){
        players[i] = make_shared<RandomPlayer<char>>(player_name , symbols[i]);
     }
        else if(UserChoice == 3){
        players[i] = make_shared<FourInARow_MinimaxPlayer>(player_name , symbols[i]);
     }
    }
    return players;
}

//=====================SmartAI======================
FourInARow_MinimaxPlayer::FourInARow_MinimaxPlayer(string name, char symbol)
    : Player<char>(std::move(name), symbol, PlayerType::AI) {}

char FourInARow_MinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FourInARow_MinimaxPlayer::evaluate(const Board<char>& b) const {
    char mine_ch = symbol, opp_ch = opponent_symbol();
    int rws = b.get_rows(), cls = b.get_columns();
    int score = 0;

    for (int r = 0; r < rws; ++r)                  
        if (b.get_cell(r, cls / 2) == mine_ch) score += 3;

    const int dr[4] = {0, 1, 1, -1};               
    const int dc[4] = {1, 0, 1, 1};

    for (int r = 0; r < rws; ++r)
        for (int c = 0; c < cls; ++c)
            for (int d = 0; d < 4; ++d) {
                int mine = 0, theirs = 0, empty = 0;
                bool ok = true;
                for (int k = 0; k < 4; ++k) {      
                    int rr = r + k * dr[d], cc = c + k * dc[d];
                    if (!b.in_bounds(rr, cc)) { ok = false; break; }
                    char ch = b.get_cell(rr, cc);
                    if (ch == mine_ch) ++mine;
                    else if (ch == opp_ch) ++theirs;
                    else ++empty;
                }
                if (!ok) continue;
                if (mine == 3 && empty == 1) score += 5;
                else if (mine == 2 && empty == 2) score += 2;
                if (theirs == 3 && empty == 1) score -= 4;
            }
    return score;
}

int FourInARow_MinimaxPlayer::minimax(Board<char>& sim, int depth, int alpha, int beta,
                                      bool maximizing, const Player<char>& me,
                                      const Player<char>& opp) const {
    if (sim.is_win(me))  return 100000 - depth;    
    if (sim.is_win(opp)) return depth - 100000;    
    if (sim.is_draw(me)) return 0;
    if (depth >= MAX_DEPTH) return evaluate(sim);  

    char who = maximizing ? symbol : opponent_symbol();
    vector<Move<char>> moves = sim.get_valid_moves(who);
    sort(moves.begin(), moves.end(), [](const Move<char>& a, const Move<char>& b) {
        return abs(a.get_y() - 3) < abs(b.get_y() - 3); 
    });

    if (maximizing) {
        int best = numeric_limits<int>::min();
        for (const auto& m : moves) {
            sim.update_board(m);
            best = max(best, minimax(sim, depth + 1, alpha, beta, false, me, opp));
            sim.undo_move(m);
            alpha = max(alpha, best);
            if (alpha >= beta) break;
        }
        return best;
    }
    int best = numeric_limits<int>::max();
    for (const auto& m : moves) {
        sim.update_board(m);
        best = min(best, minimax(sim, depth + 1, alpha, beta, true, me, opp));
        sim.undo_move(m);
        beta = min(beta, best);
        if (alpha >= beta) break;
    }
    return best;
}

optional<Move<char>> FourInARow_MinimaxPlayer::choose_move() {
    const Board<char>* real = get_board_ptr();
    if (!real) return nullopt;
    unique_ptr<Board<char>> sim = real->clone();
    if (!sim) return nullopt;

    Player<char> me(name, symbol, PlayerType::AI);                       
    Player<char> opp("Opponent", opponent_symbol(), PlayerType::HUMAN);

    vector<Move<char>> moves = sim->get_valid_moves(symbol);
    if (moves.empty()) return nullopt;
    sort(moves.begin(), moves.end(), [](const Move<char>& a, const Move<char>& b) {
        return abs(a.get_y() - 3) < abs(b.get_y() - 3);
    });

    int best_score = numeric_limits<int>::min();
    int alpha = numeric_limits<int>::min();
    int beta = numeric_limits<int>::max();
    optional<Move<char>> best_move = moves[0];

    for (const auto& m : moves) {
        sim->update_board(m);
        int score = minimax(*sim, 1, alpha, beta, false, me, opp);
        sim->undo_move(m);
        if (score > best_score) { best_score = score; best_move = m; }
        alpha = max(alpha, best_score);
    }
    return best_move;
}

//=====================play()=======================
void play_Four_in_a_row(){
    auto ui = make_shared<FourInARow_UI>();
    auto board = make_shared<FourInARow_Board>();
    auto players = ui->setup_players();
    GameEngine<char> game(board , players , ui);
    game.run();

    ui->display_board_matrix(board->get_board_matrix());
}



