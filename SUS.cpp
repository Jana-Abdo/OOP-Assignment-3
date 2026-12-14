#include "SUS.h"
#include <iostream>
#include <limits>

using namespace bgf;
using namespace std;

//================Board================
sus_Board :: sus_Board() : Board<char> (3 , 3 ,' '){}

int sus_Board :: get_score_s() const {
    return score_s;
}

int sus_Board :: get_score_u() const {
    return score_u;
}

bool sus_Board :: update_board(const Move<char>&move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x,y) || board[x][y] !=' '){return false;}

    
    board[x][y] = symbol;
    ++n_moves;
    int points = count_sus(x,y,symbol);
    if (symbol == 'S'){
        score_s += points;
    }
    else if (symbol == 'U'){
        score_u += points;
    }
        
    return true;
    
           
}

int sus_Board :: count_sus (int x ,int y ,char symbl) const {
    int counts = 0;

    if(symbl == 'U'){
     int delta_x [4] = {0,1,1,1};
     int delta_y [4] = {1,0,1,-1};

     for (int i = 0 ; i < 4 ; i++){

     int old_x = x - delta_x[i];
     int old_y = y - delta_y[i];
     int new_x = x + delta_x[i];
     int new_y = y + delta_y[i];

        if (!in_bounds(old_x , old_y) || !in_bounds(new_x ,new_y)){
            continue;
        }
        if (board[old_x][old_y] == 'S' && board[new_x][new_y] == 'S'){counts ++;}
     }
    }
    else if (symbl == 'S'){
        int delta2x[8] = {0,0,1,-1,1,-1,1,-1};
    int delta2y[8] = {1,-1,0,0,1,-1,-1,1};
    for(int i = 0 ; i < 8 ;i++){
        int xu = x + delta2x[i];
        int yu = y + delta2y[i];
        int xs = x + 2*delta2x[i];
        int ys = y + 2*delta2y[i];

        if (!in_bounds(xu , yu) || !in_bounds(xs ,ys)){
            continue;
        }
        if (board[xu][yu] == 'U' && board[xs][ys] == 'S'){counts ++;}
    }
    }
    return counts;
}

bool sus_Board::is_win(const Player<char>&player) const {
    char s = player.get_symbol();
    
    if ((score_s > score_u && s == 'S' && n_moves == 9) || (score_u > score_s && s == 'U' && n_moves == 9)){
        return true;
    }
    return false;     
}

bool sus_Board::is_lose(const Player<char>&player) const {
    char s = player.get_symbol();
    
    if ((score_s < score_u && s == 'S' && n_moves == 9) || (score_u < score_s && s == 'U' && n_moves == 9)){
        return true;
    } 
    return false;
}

bool sus_Board :: is_draw(const Player<char>&player) const {
    if(n_moves == 9 && !is_win(player) && !is_lose(player)){return true;}
    return false;
}

vector<Move<char>> sus_Board :: get_valid_moves(char symbol) const {
    vector<Move<char>> valid_moves;
    for (int i = 0 ; i < 3 ; i++){
        for (int j = 0 ; j < 3 ; j++){
            if (board[i][j] == ' '){
                valid_moves.push_back(Move<char>(i , j , symbol));

            }
        }
    }
    return valid_moves;
}

unique_ptr<Board<char>> sus_Board::clone() const {
    return make_unique<sus_Board>(*this);   
}

bool sus_Board::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == ' ') return false;

    char ch = board[x][y];
    int pts = count_sus(x, y, ch);          
    if (ch == 'S') score_s -= pts;
    else           score_u -= pts;

    board[x][y] = ' ';
    --n_moves;
    return true;
}


//========================UI===========================
sus_UI::sus_UI():ConsoleUI<char>(3){}

optional<Move<char>> sus_UI :: get_human_move(const Player<char>& player){
    int x;
    int y;
    cout<<"\n"<< player.get_name() <<" [ "<< player.get_symbol() <<" ] "<< "Enter row number (0 to 2):"<<"\n"<< "Enter column number (0 to 2):"<<"\n";
    while (!(cin >> x >>y) || x < 0 || x > 2|| y < 0 || y > 2){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Invalid input . PLEASE Enter an integer number from 0 to 2: ";
    }
    Move<char> move = Move<char>(x , y , player.get_symbol());
    return move;
}

array<shared_ptr<Player<char>>,2> sus_UI :: setup_players(){
    array<shared_ptr<Player<char>> , 2 > players;

    char symbols[2] = {'S', 'U'};
    string label;
    for (int i = 0 ; i < 2 ; i++){
        if(i == 0){
            label = "Player 'S' ";
        }
        else{
            label = "Player 'U' ";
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
        players[i] = make_shared<sus_MinimaxPlayer>(player_name , symbols[i]);
     }
    }
    return players;
}

//==========================SmartAI===========================
sus_MinimaxPlayer::sus_MinimaxPlayer(string name, char symbol)
    : Player<char>(std::move(name), symbol, PlayerType::AI) {}

char sus_MinimaxPlayer::opponent_symbol() const {
    return (symbol == 'S') ? 'U' : 'S';
}

int sus_MinimaxPlayer::minimax(sus_Board& sim, bool maximizing) const {
    if (sim.get_n_moves() == sim.get_rows() * sim.get_columns()) {
        int mine   = (symbol == 'S') ? sim.get_score_s() : sim.get_score_u();
        int theirs = (symbol == 'S') ? sim.get_score_u() : sim.get_score_s();
        return mine - theirs;
    }

    char who = maximizing ? symbol : opponent_symbol();  
    int best = maximizing ? numeric_limits<int>::min()
                          : numeric_limits<int>::max();

    for (const auto& m : sim.get_valid_moves(who)) {
        sim.update_board(m);                      
        int score = minimax(sim, !maximizing);     
        sim.undo_move(m);                       
        best = maximizing ? max(best, score) : min(best, score);
    }
    return best;
}

optional<Move<char>> sus_MinimaxPlayer::choose_move() {
    const Board<char>* real = get_board_ptr();
    if (!real) return nullopt;

    unique_ptr<Board<char>> copy = real->clone();           
    sus_Board* sim = dynamic_cast<sus_Board*>(copy.get()); 
    if (!sim) return nullopt;

    optional<Move<char>> best_move = nullopt;
    int best_score = numeric_limits<int>::min();

    for (const auto& m : sim->get_valid_moves(symbol)) {
        sim->update_board(m);
        int score = minimax(*sim, false);   
        sim->undo_move(m);
        if (score > best_score) { best_score = score; best_move = m; }
    }
    return best_move;
}

//===================play()==========================
void play_SUS(){
    auto ui = make_shared<sus_UI>();
    auto board = make_shared<sus_Board>();
    auto players = ui->setup_players();
    GameEngine<char> game(board , players , ui);
    game.run();

    ui->display_board_matrix(board->get_board_matrix());
    cout <<"The S player score = "<<board -> get_score_s()<<"\n";
    cout <<"The U player score = "<<board -> get_score_u()<<"\n";
}






