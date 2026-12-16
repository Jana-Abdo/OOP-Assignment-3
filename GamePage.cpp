#include "GamePage.h"

#include <QComboBox>
#include <QFrame>
#include <QFutureWatcher>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrentRun>

GamePage::GamePage(QWidget* parent) : QWidget(parent) {
    setObjectName("gamePage");
    setAttribute(Qt::WA_StyledBackground);
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(28, 20, 28, 20);
    root->setSpacing(14);

    // ---- top bar: back | title | restart ----
    auto* top = new QHBoxLayout;
    auto* backBtn = new QPushButton("←  Menu");
    backBtn->setObjectName("flatButton");
    auto* restartBtn = new QPushButton("↻  Restart");
    restartBtn->setObjectName("flatButton");
    titleLabel = new QLabel;
    titleLabel->setObjectName("gameTitle");
    titleLabel->setAlignment(Qt::AlignCenter);
    top->addWidget(backBtn);
    top->addWidget(titleLabel, 1);
    top->addWidget(restartBtn);
    root->addLayout(top);

    rulesLabel = new QLabel;
    rulesLabel->setObjectName("rules");
    rulesLabel->setAlignment(Qt::AlignCenter);
    rulesLabel->setWordWrap(true);
    root->addWidget(rulesLabel);

    // ---- gradient banner with turn / result ----
    banner = new QFrame;
    banner->setObjectName("banner");
    auto* bannerLayout = new QVBoxLayout(banner);
    statusLabel = new QLabel;
    statusLabel->setObjectName("status");
    statusLabel->setAlignment(Qt::AlignCenter);
    hintLabel = new QLabel;
    hintLabel->setObjectName("hint");
    hintLabel->setAlignment(Qt::AlignCenter);
    bannerLayout->addWidget(statusLabel);
    bannerLayout->addWidget(hintLabel);
    root->addWidget(banner);

    infoLabel = new QLabel;
    infoLabel->setObjectName("info");
    infoLabel->setAlignment(Qt::AlignCenter);
    root->addWidget(infoLabel);

    // ---- number / letter picker ----
    pickerRow = new QWidget;
    auto* pickerLayout = new QHBoxLayout(pickerRow);
    pickerLayout->setContentsMargins(0, 0, 0, 0);
    pickerLabel = new QLabel;
    picker = new QComboBox;
    picker->setMinimumWidth(90);
    pickerLayout->addStretch();
    pickerLayout->addWidget(pickerLabel);
    pickerLayout->addWidget(picker);
    pickerLayout->addStretch();
    root->addWidget(pickerRow);

    // ---- board ----
    boardWidget = new QWidget;
    grid = new QGridLayout(boardWidget);
    grid->setSpacing(8);
    boardWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    auto* boardCard = new QFrame;              // white rounded card around the board
    boardCard->setObjectName("boardCard");
    auto* cardLayout = new QHBoxLayout(boardCard);
    cardLayout->setContentsMargins(24, 24, 24, 24);
    cardLayout->addWidget(boardWidget);
    // ---- result bar on the right (hidden until the game ends) ----
    resultPanel = new QFrame;
    resultPanel->setObjectName("resultPanel");
    resultPanel->setFixedWidth(250);
    auto* resLayout = new QVBoxLayout(resultPanel);
    resLayout->setContentsMargins(20, 22, 20, 20);
    resLayout->setSpacing(12);
    auto* overLabel = new QLabel("GAME OVER");
    overLabel->setObjectName("resultSmall");
    resultTitle = new QLabel;
    resultTitle->setObjectName("resultTitle");
    resultTitle->setWordWrap(true);
    resultReason = new QLabel;
    resultReason->setObjectName("resultReason");
    resultReason->setWordWrap(true);
    auto* againBtn = new QPushButton("Play Again");
    againBtn->setObjectName("playButton");
    againBtn->setCursor(Qt::PointingHandCursor);
    auto* menuBtn = new QPushButton("Back to Menu");
    menuBtn->setObjectName("resultMenuButton");
    menuBtn->setCursor(Qt::PointingHandCursor);
    resLayout->addWidget(overLabel);
    resLayout->addWidget(resultTitle);
    resLayout->addWidget(resultReason);
    resLayout->addStretch();
    resLayout->addWidget(againBtn);
    resLayout->addWidget(menuBtn);
    resultPanel->hide();

    auto* boardRow = new QHBoxLayout;
    boardRow->setSpacing(22);
    boardRow->addStretch();
    boardRow->addWidget(boardCard);
    boardRow->addWidget(resultPanel);
    boardRow->addStretch();
    root->addSpacing(10);
    root->addLayout(boardRow);
    root->addStretch(1);

    connect(backBtn, &QPushButton::clicked, this, [this] {
        session.reset();          // stops any computer move from being applied
        emit backToMenu();
    });
    connect(restartBtn, &QPushButton::clicked, this, [this] { startGame(gameIndex, choices); });
    connect(againBtn, &QPushButton::clicked, this, [this] { startGame(gameIndex, choices); });
    connect(menuBtn, &QPushButton::clicked, this, [this] {
        session.reset();
        emit backToMenu();
    });
}

void GamePage::startGame(int index, const std::array<PlayerChoice, 2>& players) {
    gameIndex = index;
    choices = players;
    session = createGameSession(index, players);
    selectedRow = selectedCol = -1;
    computerBusy = false;
    computerFailures = 0;
    gameOverShown = false;
    notice.clear();
    lastTexts.clear();
    lastMove.clear();
    resultPanel->hide();

    const GameInfo& info = gameInfo(index);
    titleLabel->setText(info.title);
    rulesLabel->setText(info.rules);
    banner->setStyleSheet(QString("#banner { border-radius: 16px;"
                                  " background: qlineargradient(x1:0,y1:0,x2:1,y2:1, stop:0 %1, stop:1 %2); }")
                              .arg(info.colorA.name(), info.colorB.name()));

    InputMode mode = session->inputMode();
    pickerRow->setVisible(mode == InputMode::Number || mode == InputMode::Letter);
    pickerLabel->setText(mode == InputMode::Number ? "Number to place:" : "Letter to place:");

    buildBoard();
    refresh();
    runComputerIfNeeded();
}

void GamePage::buildBoard() {
    for (auto& row : cells)
        for (auto* b : row) b->deleteLater();
    cells.clear();

    int rows = session->rows(), cols = session->cols();
    int size = (rows * cols > 25) ? 66 : (cols >= 5 ? 76 : 100);

    cells.resize(rows);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            auto* b = new QPushButton;
            b->setFixedSize(size, size);
            b->setCursor(Qt::PointingHandCursor);
            QFont f = b->font();
            f.setPointSize(size / 3);
            f.setBold(true);
            b->setFont(f);
            QSizePolicy sp = b->sizePolicy();
            sp.setRetainSizeWhenHidden(true);   // keeps pyramid / diamond shape
            b->setSizePolicy(sp);
            connect(b, &QPushButton::clicked, this, [this, r, c] { onCellClicked(r, c); });
            grid->addWidget(b, r, c);
            cells[r].push_back(b);
        }
    }
}

QString GamePage::hintText() const {
    switch (session->inputMode()) {
    case InputMode::Column: return "Click any cell in a column to drop your piece";
    case InputMode::Number: return "Pick a number below, then click an empty cell";
    case InputMode::Letter: return "Pick a letter below, then click an empty cell";
    case InputMode::Slide:
        return selectedRow < 0 ? "Click one of your pieces"
                               : "Now click an empty cell next to it (up / down / left / right)";
    default: return "Click an empty cell";
    }
}

QString GamePage::cellStyle(const CellView& v, bool selected, bool clickable, bool lastMoveCell) const {
    const GameInfo& info = gameInfo(gameIndex);
    QString bg = "#FFFFFF", fg = "#1F2433", border = "#D5DDEA";

    if (v.hidden) {
        bg = "#E3E9F4";
        fg = "#8A94A8";
    } else if (v.owner == 0 || v.owner == 1) {
        QColor c = (v.owner == 0) ? info.colorA : info.colorB;
        bg = QString("qlineargradient(x1:0,y1:0,x2:1,y2:1, stop:0 %1, stop:1 %2)")
                 .arg(c.lighter(112).name(), c.darker(118).name());
        fg = "#FFFFFF";
        border = c.darker(130).name();
    } else if (!v.text.isEmpty()) {
        bg = "#E9EEF8";   // letters in Word game
    }
    if (lastMoveCell) border = "#F5B942";   // gold = the move that was just played
    if (selected) border = "#1F2433";

    QString hover = clickable && v.text.isEmpty() && !v.hidden
                        ? QString("QPushButton:hover { background: %1; border-color: %2; }")
                              .arg(QColor(info.colorA).lighter(170).name(), info.colorA.name())
                        : QString();

    int fontPx = cells.isEmpty() ? 30 : cells[0][0]->width() * 2 / 5;
    return QString("QPushButton { background: %1; color: %2; border: %3px solid %4; border-radius: 14px;"
                   " font-size: %5px; font-weight: 800; }"
                   "QPushButton:disabled { color: %2; }")
               .arg(bg, fg).arg((selected || lastMoveCell) ? 4 : 2).arg(border).arg(fontPx) + hover;
}

void GamePage::refresh() {
    if (!session) return;
    bool over = session->isOver();
    bool humanTurn = !over && session->currentIsHuman() && !computerBusy;
    int current = session->currentPlayerIndex();
    QString symbolLabel = gameInfo(gameIndex).playerLabels[current];

    // ---- banner ----
    if (over) {
        statusLabel->setText("🏆  " + session->resultMessage());
        hintLabel->setText("See the result on the right");
    } else if (computerBusy || !session->currentIsHuman()) {
        statusLabel->setText(session->currentPlayerName() + "  (" + symbolLabel + ")  is thinking…");
        hintLabel->setText(" ");
    } else {
        statusLabel->setText(session->currentPlayerName() + "'s turn  (" + symbolLabel + ")");
        hintLabel->setText(notice.isEmpty() ? hintText() : "⚠  " + notice);
    }
    infoLabel->setText(session->extraInfo());
    infoLabel->setVisible(!infoLabel->text().isEmpty());

    // ---- picker (numbers / letters) ----
    if (session->inputMode() == InputMode::Number || session->inputMode() == InputMode::Letter) {
        int keep = picker->currentData().isValid() ? picker->currentData().toInt() : -1;
        picker->blockSignals(true);
        picker->clear();
        for (int v : session->pickerValues()) {
            QString text = (session->inputMode() == InputMode::Letter) ? QString(QChar(v)) : QString::number(v);
            picker->addItem(text, v);
        }
        int idx = picker->findData(keep);
        if (idx >= 0) picker->setCurrentIndex(idx);
        picker->blockSignals(false);
        picker->setEnabled(humanTurn);
    }

    // ---- cells ----
    // ---- find which cells the last move changed ----
    int rows = session->rows(), cols = session->cols();
    QVector<QVector<CellView>> views(rows, QVector<CellView>(cols));
    QVector<QVector<QString>> texts(rows, QVector<QString>(cols));
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            views[r][c] = session->cell(r, c);
            texts[r][c] = views[r][c].text;
        }
    if (!lastTexts.isEmpty() && texts != lastTexts) {
        QVector<QVector<bool>> changed(rows, QVector<bool>(cols, false));
        int count = 0;
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (texts[r][c] != lastTexts[r][c] && !texts[r][c].isEmpty()) { changed[r][c] = true; ++count; }
        // more than 2 cells at once = Memory board being revealed -> keep the old highlight
        if (count >= 1 && count <= 2) lastMove = changed;
    }
    lastTexts = texts;

    // ---- cells ----
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            const CellView& v = views[r][c];
            QPushButton* b = cells[r][c];
            bool isLast = !lastMove.isEmpty() && lastMove[r][c];
            b->setVisible(v.visible);
            b->setText(v.text);
            b->setEnabled(humanTurn);
            b->setStyleSheet(cellStyle(v, r == selectedRow && c == selectedCol, humanTurn, isLast));
        }
    }

    if (over && !gameOverShown) {
        gameOverShown = true;
        showResultPanel();
    }
}

void GamePage::onCellClicked(int r, int c) {
    if (!session || session->isOver() || !session->currentIsHuman() || computerBusy) return;

    bool ok = false;
    switch (session->inputMode()) {
    case InputMode::Slide:
        // first click (or clicking another own piece) = select the piece
        if (session->isCurrentPlayersPiece(r, c)) {
            selectedRow = r;
            selectedCol = c;
            notice.clear();
            refresh();
            return;
        }
        if (selectedRow < 0) {
            notice = "Select one of your own pieces first";
            refresh();
            return;
        }
        ok = session->humanSlide(selectedRow, selectedCol, r, c);
        if (ok) selectedRow = selectedCol = -1;
        break;
    case InputMode::Number:
    case InputMode::Letter:
        if (picker->count() == 0) return;
        ok = session->humanMove(r, c, picker->currentData().toInt());
        break;
    default:
        ok = session->humanMove(r, c, 0);
    }

    notice = ok ? QString() : QString("Invalid move — try again");
    refresh();
    runComputerIfNeeded();
}

void GamePage::runComputerIfNeeded() {
    if (!session || session->isOver() || session->currentIsHuman() || computerBusy) return;

    computerBusy = true;
    refresh();

    std::shared_ptr<IGameSession> s = session;
    // small delay so the human can see the board before the computer plays
    QTimer::singleShot(450, this, [this, s] {
        if (s != session) return;   // game was restarted or closed
        auto* watcher = new QFutureWatcher<void>(this);
        connect(watcher, &QFutureWatcher<void>::finished, this, [this, s, watcher] {
            watcher->deleteLater();
            if (s != session) return;
            bool ok = s->applyComputerMove();
            computerBusy = false;
            if (!ok && ++computerFailures > 30) {
                statusLabel->setText("The computer could not find a valid move.");
                return;
            }
            if (ok) computerFailures = 0;
            refresh();
            runComputerIfNeeded();
        });
        // Smart AI search runs in a background thread so the window does not freeze
        watcher->setFuture(QtConcurrent::run([s] { s->computeComputerMove(); }));
    });
}

void GamePage::showResultPanel() {
    if (!session) return;
    QString result = session->resultMessage();
    resultTitle->setText(result);

    QString reason;
    if (result.startsWith("Draw"))
        reason = "Nobody completed a winning line before the game ended.";
    else
        reason = "Look at the board: the cell with the gold border is the last move "
                 "that was played and decided the game.";
    if (!session->extraInfo().isEmpty())
        reason += "\n\n" + session->extraInfo();
    resultReason->setText(reason);
    resultPanel->show();
}
