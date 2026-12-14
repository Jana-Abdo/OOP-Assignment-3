#include "MemoryGame.h"
#include "numerical-game.h"
#include "InfinitlyBoard.h"
#include "SUS.h"
#include "Four-in-a-row.h"
#include "DiamondGame.h"
#include "fivebyfive.h"
#include "MisereGame.h"
#include "wordgame.h"
#include "Tic-Tac-Toe4.h"
#include "Pyramid Tic-Tac-Toe.h"

using namespace std;
void Menu (){
    cout << "** Welcome to our Games **\n";
    cout << " Choose one of the following games: (Write the number only) \n";
    cout << " 1-  Memory \n";
    cout << " 2-  Numerical \n";
    cout << " 3-  Infinity \n";
    cout << " 4-  Four in a row (connect four) \n";
    cout << " 5-  SUS \n";
    cout << " 6-  Diamond \n";
    cout << " 7-  Misere\n";
    cout << " 8-  Five by Five\n";
    cout << " 9-  Word game \n";
    cout << " 10- Tic-Tac-Toe 4\n";
    cout << " 11- Pyramid Tic-Tac-Toe\n";
    cout << "Choose 0 for Exit \n";
}

void Playing_Loop(){
    bool GamesRun = true;
    int input;
    
    while(GamesRun){
        Menu();
        if(!(cin >> input)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max() , '\n');
        }
        if (input == 0){
            break;
        }
        else if (input == 1){
            play_memory();
        }
        else if (input == 2){
            play_numerical();
        }
        else if (input == 3){
            play_InfinitlyBoard();
        }
        else if (input == 4){
            play_Four_in_a_row();
        }
        else if (input == 5){
            play_SUS();
        }
        else if (input == 6){
            play_DiamondGame();
        }
        else if (input == 7){
            play_MisereGame();
        }
        else if (input == 8){
            play_fivebyfive();
        }
        else if (input == 9){
            play_word();
        }
        else if (input == 10){
            play_Tic-Tac-Toe4();
        }
        else if (input == 11){
            play_Pyramid Tic-Tac-Toe();
        }
    }
}

int main(){
    Playing_Loop();
}

