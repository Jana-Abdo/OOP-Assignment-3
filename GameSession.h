#pragma once
// ============================================================================
//  GameSession.h
//  A small interface that sits between the Qt screens and the game classes.
//  The GUI only talks to IGameSession, so it never needs to know whether the
//  game uses Board<char> or Board<int>, or which game it is.
// ============================================================================

#include <QColor>
#include <QList>
#include <QString>
#include <QStringList>
#include <array>
#include <memory>

// How a human makes a move in this game
enum class InputMode {
    Place,   // click an empty cell (most games)
    Column,  // click anywhere in a column, piece falls down (Four in a row)
    Slide,   // click your piece, then click the empty cell next to it (Tic-Tac-Toe 4x4)
    Number,  // pick a number, then click a cell (Numerical)
    Letter   // pick a letter, then click a cell (Word game)
};

// 0 = Human, 1 = Random computer, 2 = Smart AI
enum class PlayerKind { Human = 0, Random = 1, SmartAI = 2 };

struct PlayerChoice {
    QString name;
    PlayerKind kind = PlayerKind::Human;
};

// What one board cell should look like
struct CellView {
    QString text;          // what to write on the cell
    bool visible = true;   // false = cell is not part of the board (pyramid corners, diamond walls)
    bool hidden = false;   // true = occupied but hidden (Memory game)
    int owner = -1;        // 0 = first player's piece, 1 = second player's piece, -1 = empty/other
};

class IGameSession {
public:
    virtual ~IGameSession() = default;

    // ---- board shape & contents ----
    virtual int rows() const = 0;
    virtual int cols() const = 0;
    virtual CellView cell(int r, int c) const = 0;

    // ---- whose turn / state ----
    virtual QString currentPlayerName() const = 0;
    virtual int currentPlayerIndex() const = 0;   // 0 or 1
    virtual bool currentIsHuman() const = 0;
    virtual bool isOver() const = 0;
    virtual QString resultMessage() const = 0;
    virtual QString extraInfo() const = 0;        // scores etc. (empty if none)

    // ---- human input ----
    virtual InputMode inputMode() const = 0;
    virtual bool humanMove(int r, int c, int value) = 0;               // value = number/letter, ignored otherwise
    virtual bool humanSlide(int fromR, int fromC, int toR, int toC) = 0;
    virtual bool isCurrentPlayersPiece(int r, int c) const = 0;        // for Slide mode
    virtual QList<int> pickerValues() const = 0;                       // numbers / letters the human may pick

    // ---- computer players ----
    // computeComputerMove() may run on a background thread (it only reads a copy of the board).
    // applyComputerMove() must run on the GUI thread.
    virtual void computeComputerMove() = 0;
    virtual bool applyComputerMove() = 0;
};

// Info shown on the menu card of each game
struct GameInfo {
    int number;         // number shown on the card (1..11, same order as the assignment PDF)
    bool group;         // true = group game, false = individual (solo) game
    QString title;
    QString rules;
    QColor colorA;      // gradient start (from your palette)
    QColor colorB;      // gradient end
    bool hasSmartAI;
    std::array<QString, 2> playerLabels;   // e.g. "Player X", "Player O"
    QStringList icon;   // small picture for the menu card: one string per row
                        // '.' = empty cell, ' ' = no cell, '*' = dot, any other char is drawn
    QList<int> iconLine;   // optional line through the picture: {row1, col1, row2, col2}
};

int gameCount();
const GameInfo& gameInfo(int index);
std::unique_ptr<IGameSession> createGameSession(int index, const std::array<PlayerChoice, 2>& players);
