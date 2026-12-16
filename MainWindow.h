#pragma once
// Main window: menu page (game cards + players panel) and the game page.

#include "GameSession.h"
#include <QMainWindow>

class QStackedWidget;
class QButtonGroup;
class QPushButton;
class QLabel;
class GamePage;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    QWidget* buildMenuPage();
    QWidget* buildGameCard(int index);
    QWidget* buildPlayersPanel();
    void selectGame(int index);
    void startSelectedGame();

    QStackedWidget* stack;
    QWidget* menuPage;
    GamePage* gamePage;

    QButtonGroup* cardGroup;
    QButtonGroup* kindGroup[2];      // Human / Random / Smart AI for each player
    QPushButton* playButton;
    QStackedWidget* sideStack;     // right column: hint first, players panel after choosing a game
    QWidget* playersPanel;
    QLabel* selectedTitle;
    QLabel* selectedRules;
    int selectedGame = -1;
};
