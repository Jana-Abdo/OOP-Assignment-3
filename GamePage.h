#pragma once
// The screen that shows one game: banner with whose turn it is, the board, and controls.

#include "GameSession.h"
#include <QVector>
#include <QWidget>

class QLabel;
class QComboBox;
class QPushButton;
class QGridLayout;
class QFrame;

class GamePage : public QWidget {
    Q_OBJECT
public:
    explicit GamePage(QWidget* parent = nullptr);
    void startGame(int gameIndex, const std::array<PlayerChoice, 2>& players);

signals:
    void backToMenu();

private:
    void buildBoard();
    void refresh();
    void onCellClicked(int r, int c);
    void runComputerIfNeeded();
    void showResultPanel();
    QString cellStyle(const CellView& view, bool selected, bool clickable, bool lastMoveCell) const;
    QString hintText() const;

    int gameIndex = -1;
    std::array<PlayerChoice, 2> choices;
    std::shared_ptr<IGameSession> session;

    QFrame* banner;
    QLabel* titleLabel;
    QLabel* rulesLabel;
    QLabel* statusLabel;
    QLabel* hintLabel;
    QLabel* infoLabel;
    QWidget* pickerRow;
    QLabel* pickerLabel;
    QComboBox* picker;
    QWidget* boardWidget;
    QFrame* resultPanel;      // right-side bar shown when the game ends
    QLabel* resultTitle;
    QLabel* resultReason;
    QGridLayout* grid;
    QVector<QVector<QPushButton*>> cells;

    int selectedRow = -1, selectedCol = -1;   // for 4x4 sliding
    bool computerBusy = false;
    int computerFailures = 0;
    bool gameOverShown = false;
    QString notice;                          // e.g. "Invalid move"
    QVector<QVector<QString>> lastTexts;     // board text after the previous refresh
    QVector<QVector<bool>> lastMove;         // cells changed by the most recent move (gold border)
};
