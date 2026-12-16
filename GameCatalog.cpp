// ============================================================================
//  GameCatalog.cpp
//  Connects the 11 existing games (their Board / AI classes) to the Qt GUI.
//  This is the ONLY GUI file that includes the game headers.
// ============================================================================

#include "GameSession.h"

#include "MemoryGame.h"
#include "numerical-game.h"
#include "InfinitlyBoard.h"
#include "Four-in-a-row.h"
#include "SUS.h"
#include "DiamondGame.h"
#include "MisereGame.h"
#include "fivebyfive.h"
#include "wordgame.h"
#include "Tic-Tac-Toe4.h"
#include "Pyramid Tic-Tac-Toe.h"

#include <functional>
#include <optional>

namespace {

// ---------------------------------------------------------------------------
//  EngineSession<T> : wraps bgf::GameEngine<T> so the GUI can use it
// ---------------------------------------------------------------------------
template <typename T>
class EngineSession : public IGameSession {
public:
    using PlayerPtr = std::shared_ptr<bgf::Player<T>>;
    using Players = std::array<PlayerPtr, 2>;

    struct Config {
        InputMode mode = InputMode::Place;
        // Custom look of a cell. If empty, the default (blank / symbol) is used.
        std::function<CellView(int r, int c, T value, const Players&)> cellView;
        // Extra text under the status (scores...). Optional.
        std::function<QString(const bgf::Board<T>&)> extra;
        // Values for the number / letter picker. Optional.
        std::function<QList<int>(const bgf::Board<T>&, int playerIndex)> picker;
        T blank{};
    };

    EngineSession(std::shared_ptr<bgf::Board<T>> b, Players p, Config c)
        : board(std::move(b)), players(p), cfg(std::move(c)), engine(board, players, nullptr) {}

    int rows() const override { return board->get_rows(); }
    int cols() const override { return board->get_columns(); }

    CellView cell(int r, int c) const override {
        // While playing, show the display matrix (Memory hides cells).
        // When the game is over, reveal the real board.
        const auto matrix = isOver() ? board->get_board_matrix() : board->get_display_matrix();
        T v = matrix[r][c];
        if (cfg.cellView) return cfg.cellView(r, c, v, players);

        CellView view;
        if (v == cfg.blank) return view;
        view.text = QString(QChar(static_cast<char>(v)));
        if (v == players[0]->get_symbol()) view.owner = 0;
        else if (v == players[1]->get_symbol()) view.owner = 1;
        return view;
    }

    int currentPlayerIndex() const override {
        return (&engine.get_current_player() == players[0].get()) ? 0 : 1;
    }
    QString currentPlayerName() const override {
        return QString::fromStdString(engine.get_current_player().get_name());
    }
    bool currentIsHuman() const override {
        return engine.get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }
    bool isOver() const override { return engine.get_status() != bgf::GameStatus::IN_PROGRESS; }
    QString resultMessage() const override { return QString::fromStdString(engine.get_status_message()); }
    QString extraInfo() const override { return cfg.extra ? cfg.extra(*board) : QString(); }

    InputMode inputMode() const override { return cfg.mode; }

    bool humanMove(int r, int c, int value) override {
        if (isOver() || !currentIsHuman()) return false;
        T sym = engine.get_current_player().get_symbol();
        switch (cfg.mode) {
        case InputMode::Column: return engine.submit_move(bgf::Move<T>(0, c, sym));
        case InputMode::Number:
        case InputMode::Letter: return engine.submit_move(bgf::Move<T>(r, c, static_cast<T>(value)));
        default:                return engine.submit_move(bgf::Move<T>(r, c, sym));
        }
    }

    bool humanSlide(int fr, int fc, int tr, int tc) override {
        if (isOver() || !currentIsHuman()) return false;
        T sym = engine.get_current_player().get_symbol();
        return engine.submit_move(bgf::Move<T>(tr, tc, sym, fr, fc));
    }

    bool isCurrentPlayersPiece(int r, int c) const override {
        return board->get_cell(r, c) == engine.get_current_player().get_symbol();
    }

    QList<int> pickerValues() const override {
        return cfg.picker ? cfg.picker(*board, currentPlayerIndex()) : QList<int>();
    }

    void computeComputerMove() override {
        pending = players[currentPlayerIndex()]->choose_move();
    }

    bool applyComputerMove() override {
        if (!pending) return false;
        bool ok = engine.submit_move(*pending);
        pending.reset();
        return ok;
    }

private:
    std::shared_ptr<bgf::Board<T>> board;
    Players players;
    Config cfg;
    bgf::GameEngine<T> engine;
    std::optional<bgf::Move<T>> pending;
};

// ---------------------------------------------------------------------------
//  Helper: build the two players from the setup dialog choices
// ---------------------------------------------------------------------------
template <typename T>
using AIFactory = std::function<std::shared_ptr<bgf::Player<T>>(const std::string&, T)>;

template <typename T>
std::array<std::shared_ptr<bgf::Player<T>>, 2> makePlayers(const std::array<PlayerChoice, 2>& choices,
                                                            std::array<T, 2> symbols,
                                                            AIFactory<T> makeAI) {
    std::array<std::shared_ptr<bgf::Player<T>>, 2> result;
    for (int i = 0; i < 2; ++i) {
        std::string name = choices[i].name.toStdString();
        switch (choices[i].kind) {
        case PlayerKind::SmartAI:
            if (makeAI) { result[i] = makeAI(name, symbols[i]); break; }
            [[fallthrough]]; // games without Smart AI use Random instead
        case PlayerKind::Random:
            result[i] = std::make_shared<bgf::RandomPlayer<T>>(name, symbols[i]);
            break;
        default:
            result[i] = std::make_shared<bgf::Player<T>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return result;
}

template <typename T, typename AI>
AIFactory<T> ai() {
    return [](const std::string& n, T s) { return std::make_shared<AI>(n, s); };
}

template <typename BoardT, typename T>
std::unique_ptr<IGameSession> makeSession(std::shared_ptr<BoardT> b,
                                          std::array<std::shared_ptr<bgf::Player<T>>, 2> p,
                                          typename EngineSession<T>::Config cfg = {}) {
    return std::make_unique<EngineSession<T>>(b, p, std::move(cfg));
}

// ---------------------------------------------------------------------------
//  Palette (from the gradient image)
// ---------------------------------------------------------------------------
const QColor P[7][2] = {
    { QColor("#FFC300"), QColor("#E0520A") },   // 0 yellow  -> orange
    { QColor("#F24CC6"), QColor("#2B1452") },   // 1 pink    -> deep purple
    { QColor("#EE4A5D"), QColor("#6B2FA3") },   // 2 coral   -> purple
    { QColor("#0B95CC"), QColor("#16306E") },   // 3 teal    -> navy
    { QColor("#2340BA"), QColor("#4A1BA0") },   // 4 indigo  -> violet
    { QColor("#00A5F7"), QColor("#0048AD") },   // 5 sky     -> royal blue
    { QColor("#EF3131"), QColor("#7B0A0A") },   // 6 red     -> maroon
};

// Games in the SAME ORDER as the assignment PDF, numbered 1..11
// (number, group?, title, rules, colorA, colorB, smartAI?, player labels, icon rows, icon line)
const QVector<GameInfo> GAMES = {
    { 1, false, "SUS", "Place your letter (S or U). Each S-U-S you complete scores a point. Most points wins.",
      P[2][0], P[2][1], true, { "Player S", "Player U" },
      { "SSS", "SUU", "USS" }, { 0, 0, 2, 2 } },
    { 2, false, "Four-in-a-row", "6 x 7 grid. Your mark drops to the lowest empty cell of a column. Connect 4 to win.",
      P[5][0], P[5][1], true, { "Player X", "Player O" },
      { ".......", ".......", ".......", "...O...", "...XO..", "..OXXO." }, {} },
    { 3, false, "5 x 5 Tic-Tac-Toe", "After 24 moves, whoever has more 3-in-a-rows wins.",
      P[0][0], P[0][1], true, { "Player X", "Player O" },
      { "OXOX.", "XOOOX", "OXXXO", "XOXOX", "OXOXO" }, { 1, 1, 1, 3 } },
    { 4, false, "Word Tic-Tac-Toe", "Place any letter. First to form a valid 3-letter word wins.",
      P[3][0], P[3][1], true, { "Player A", "Player B" },
      { "C..", ".A.", "..T" }, { 0, 0, 2, 2 } },
    { 5, false, "Misere Tic-Tac-Toe", "Reverse rules: whoever completes 3 in a row LOSES.",
      P[4][0], P[4][1], true, { "Player X", "Player O" },
      { "O..", ".O.", "..O" }, { 0, 0, 2, 2 } },
    { 6, false, "Diamond Tic-Tac-Toe", "Diamond board. Win with a line of 3 AND a line of 4 in different directions.",
      P[1][0], P[1][1], true, { "Player X", "Player O" },
      { "  O  ", " XOX ", "XXOX.", " .O. ", "  .  " }, {} },
    { 7, false, "4 x 4 Tic-Tac-Toe", "Move one of your tokens one step (up/down/left/right). Get 3 in a row.",
      P[6][0], P[6][1], true, { "Player X", "Player O" },
      { "OXOX", "....", "....", "XOXO" }, {} },
    { 8, false, "Pyramid Tic-Tac-Toe", "Pyramid board (1 - 3 - 5 cells). Get 3 in a row.",
      P[2][0], P[2][1], true, { "Player X", "Player O" },
      { "  O  ", " O.O ", "XXX.." }, { 2, 0, 2, 2 } },
    { 9, true, "Numerical Tic-Tac-Toe", "Player 1 uses odd numbers, Player 2 even. Make any line sum to 15.",
      P[0][0], P[0][1], false, { "Player 1 (Odd)", "Player 2 (Even)" },
      { "8..", ".2.", "..5" }, { 0, 0, 2, 2 } },
    { 10, true, "Infinity Tic-Tac-Toe", "After 6 moves the oldest mark vanishes every turn. Get 3 in a row first.",
      P[3][0], P[3][1], true, { "Player X", "Player O" },
      { "xXO", "OO.", "XO." }, {} },
    { 11, true, "Memory Tic-Tac-Toe", "Classic 3x3, but every mark is hidden after it is placed. Remember them!",
      P[1][0], P[1][1], false, { "Player X", "Player O" },
      { ".??", ".??", "?.." }, {} },
};

} // namespace

// ============================================================================
//  Public functions (declared in GameSession.h)
// ============================================================================
int gameCount() { return GAMES.size(); }
const GameInfo& gameInfo(int index) { return GAMES[index]; }

std::unique_ptr<IGameSession> createGameSession(int index, const std::array<PlayerChoice, 2>& ch) {
    using CharCfg = EngineSession<char>::Config;
    const std::array<char, 2> XO = { 'X', 'O' };

    switch (GAMES[index].number) {
    case 1: { // ---- SUS ----
        CharCfg cfg; cfg.blank = ' ';
        cfg.extra = [](const bgf::Board<char>& b) {
            auto* sb = dynamic_cast<const sus_Board*>(&b);
            return sb ? QString("Score  -  S: %1    U: %2").arg(sb->get_score_s()).arg(sb->get_score_u()) : QString();
        };
        return makeSession(std::make_shared<sus_Board>(),
                           makePlayers<char>(ch, { 'S', 'U' }, ai<char, sus_MinimaxPlayer>()), cfg);
    }
    case 2: { // ---- Four in a row ----
        CharCfg cfg; cfg.mode = InputMode::Column; cfg.blank = ' ';
        return makeSession(std::make_shared<FourInARow_Board>(),
                           makePlayers<char>(ch, XO, ai<char, FourInARow_MinimaxPlayer>()), cfg);
    }
    case 3: { // ---- 5 x 5 ----
        CharCfg cfg; cfg.blank = ' ';
        cfg.extra = [](const bgf::Board<char>& b) {
            auto* fb = dynamic_cast<const fivebyfiveBoard*>(&b);
            return fb ? QString("Lines of 3  -  X: %1    O: %2    (moves %3 / 24)")
                            .arg(fb->count_sequences('X')).arg(fb->count_sequences('O')).arg(b.get_n_moves())
                      : QString();
        };
        return makeSession(std::make_shared<fivebyfiveBoard>(),
                           makePlayers<char>(ch, XO, ai<char, SmartAI>()), cfg);
    }
    case 4: { // ---- Word ----
        CharCfg cfg; cfg.mode = InputMode::Letter; cfg.blank = ' ';
        cfg.cellView = [](int, int, char v, const EngineSession<char>::Players&) {
            CellView view;
            if (v != ' ') view.text = QString(QChar(v));
            return view;
        };
        cfg.picker = [](const bgf::Board<char>&, int) {
            QList<int> letters;
            for (char c = 'A'; c <= 'Z'; ++c) letters << c;
            return letters;
        };
        return makeSession(std::make_shared<wordboard>(),
                           makePlayers<char>(ch, { 'A', 'B' }, ai<char, wordsmartai>()), cfg);
    }
    case 5: // ---- Misere ----
        return makeSession(std::make_shared<MisereBoard>(),
                           makePlayers<char>(ch, XO, ai<char, MisereMinimaxPlayer>()), CharCfg{ InputMode::Place, {}, {}, {}, ' ' });
    case 6: { // ---- Diamond ----
        CharCfg cfg; cfg.blank = ' ';
        cfg.cellView = [](int, int, char v, const EngineSession<char>::Players& p) {
            CellView view;
            if (v == '#') { view.visible = false; return view; }   // wall = not part of the board
            if (v != ' ') { view.text = QString(QChar(v)); view.owner = (v == p[0]->get_symbol()) ? 0 : 1; }
            return view;
        };
        return makeSession(std::make_shared<DiamondBoard>(),
                           makePlayers<char>(ch, XO, ai<char, DiamondMinimaxPlayer>()), cfg);
    }
    case 7: { // ---- 4 x 4 ----
        CharCfg cfg; cfg.mode = InputMode::Slide; cfg.blank = ' ';
        return makeSession(std::make_shared<TicTacToe4Board>(),
                           makePlayers<char>(ch, XO, ai<char, TicTacToe4AIPlayer>()), cfg);
    }
    case 8: { // ---- Pyramid ----
        CharCfg cfg; cfg.blank = ' ';
        cfg.cellView = [](int r, int c, char v, const EngineSession<char>::Players& p) {
            CellView view;
            bool outside = (r == 0 && c != 2) || (r == 1 && (c == 0 || c == 4));
            if (outside) { view.visible = false; return view; }
            if (v != ' ') { view.text = QString(QChar(v)); view.owner = (v == p[0]->get_symbol()) ? 0 : 1; }
            return view;
        };
        return makeSession(std::make_shared<PyramidTicTacToeBoard>(),
                           makePlayers<char>(ch, XO, ai<char, PyramidTicTacToeAIPlayer>()), cfg);
    }
    case 9: { // ---- Numerical (Board<int>) ----
        EngineSession<int>::Config cfg;
        cfg.mode = InputMode::Number;
        cfg.blank = 0;
        cfg.cellView = [](int, int, int v, const EngineSession<int>::Players&) {
            CellView view;
            if (v != 0) { view.text = QString::number(v); view.owner = (v % 2 == 1) ? 0 : 1; }
            return view;
        };
        cfg.picker = [](const bgf::Board<int>& b, int playerIndex) {
            QList<int> list;
            for (int n = (playerIndex == 0 ? 1 : 2); n <= 9; n += 2) {
                bool used = false;
                for (const auto& row : b.get_board_matrix())
                    for (int x : row) if (x == n) used = true;
                if (!used) list << n;
            }
            return list;
        };
        return makeSession(std::make_shared<NumericalBoard>(),
                           makePlayers<int>(ch, { 1, 2 }, nullptr), cfg);
    }
    case 10: // ---- Infinity ----
        return makeSession(std::make_shared<InfinitlyBoard>(),
                           makePlayers<char>(ch, XO, ai<char, XOAIPlayer>()), CharCfg{ InputMode::Place, {}, {}, {}, ' ' });
    case 11: { // ---- Memory ----
        CharCfg cfg;
        cfg.blank = ' ';
        cfg.cellView = [](int, int, char v, const EngineSession<char>::Players& p) {
            CellView view;
            if (v == '#') { view.hidden = true; view.text = "?"; }
            else if (v != ' ') {
                view.text = QString(QChar(v));
                view.owner = (v == p[0]->get_symbol()) ? 0 : 1;
            }
            return view;
        };
        return makeSession(std::make_shared<MemoryBoard>(), makePlayers<char>(ch, XO, nullptr), cfg);
    }
    }
    return nullptr;
}
