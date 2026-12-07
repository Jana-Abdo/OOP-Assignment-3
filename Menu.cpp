#include "MemoryGame.h"
#include "numerical-game.h"
#include <iostream>
#include<limits>
// #include "Games.h"
using namespace std;
void Menu (){
    cout << "** Welcome to our Games **\n";
    cout << " Choose one of the following games: (Write the number only) \n";
    cout << " 1- Memory Tic-Tac-Toe \n";
    cout << " 2- Numerical Tic-Tac-Toe \n";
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
    }
}

int main(){
    Playing_Loop();
}

