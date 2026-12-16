#include "MainWindow.h"

#include "GameIcon.h"
#include "GamePage.h"

#include <QApplication>
#include <QButtonGroup>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Board Games Hub - Assignment 3");

    stack = new QStackedWidget;
    menuPage = buildMenuPage();
    gamePage = new GamePage;
    stack->addWidget(menuPage);
    stack->addWidget(gamePage);
    setCentralWidget(stack);

    connect(gamePage, &GamePage::backToMenu, this, [this] { stack->setCurrentWidget(menuPage); });
}

// ============================================================================
//  Menu page
// ============================================================================
QWidget* MainWindow::buildMenuPage() {
    auto* page = new QWidget;
    page->setObjectName("menuPage");
    page->setAttribute(Qt::WA_StyledBackground);

    auto* outer = new QVBoxLayout(page);
    outer->setContentsMargins(0, 0, 0, 0);

    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    outer->addWidget(scroll);

    auto* content = new QWidget;
    content->setObjectName("menuContent");
    scroll->setWidget(content);

    // center a fixed-width column
    auto* center = new QHBoxLayout(content);
    center->setContentsMargins(24, 28, 24, 28);
    auto* column = new QWidget;
    column->setMaximumWidth(1080);
    center->addStretch();
    center->addWidget(column, 1);
    center->addStretch();

    auto* root = new QVBoxLayout(column);
    root->setSpacing(18);

    // ---- header: logo + title + exit ----
    auto* header = new QHBoxLayout;
    header->setSpacing(16);
    auto* logo = new QLabel("<span style='color:#E94B6A;'>&#x2715;</span>"
                            "<span style='color:#3C8DEB;'>&#x25CB;</span>");
    logo->setObjectName("logo");
    logo->setAlignment(Qt::AlignCenter);
    logo->setFixedSize(56, 56);

    auto* titles = new QVBoxLayout;
    titles->setSpacing(2);
    auto* title = new QLabel("Board Games Hub");
    title->setObjectName("menuTitle");
    auto* subtitle = new QLabel(QString("%1 games  ·  play with a friend or the computer").arg(gameCount()));
    subtitle->setObjectName("menuSubtitle");
    titles->addWidget(title);
    titles->addWidget(subtitle);

    auto* exitBtn = new QPushButton("Exit");
    exitBtn->setObjectName("flatButton");
    exitBtn->setCursor(Qt::PointingHandCursor);
    connect(exitBtn, &QPushButton::clicked, qApp, &QApplication::quit);

    header->addWidget(logo);
    header->addLayout(titles, 1);
    header->addWidget(exitBtn, 0, Qt::AlignTop);
    root->addLayout(header);

    // ---- body: games on the LEFT, players panel on the RIGHT ----
    auto* body = new QHBoxLayout;
    body->setSpacing(22);

    auto* grid = new QGridLayout;
    grid->setSpacing(16);
    cardGroup = new QButtonGroup(this);
    cardGroup->setExclusive(true);
    const int perRow = 4;
    for (int i = 0; i < gameCount(); ++i)
        grid->addWidget(buildGameCard(i), i / perRow, i % perRow);
    grid->setAlignment(Qt::AlignTop);          // keep cards together at the top
    body->addLayout(grid, 1);

    sideStack = new QStackedWidget;
    sideStack->setFixedWidth(290);
    auto* hint = new QLabel("Pick a game\nto choose the players");
    hint->setObjectName("sideHint");
    hint->setAlignment(Qt::AlignCenter);
    playersPanel = buildPlayersPanel();
    sideStack->addWidget(hint);          // page 0: before choosing a game
    sideStack->addWidget(playersPanel);  // page 1: after choosing a game
    // right column = players panel + "how to play" card under it
    auto* side = new QVBoxLayout;
    side->setSpacing(16);
    side->addWidget(sideStack);

    auto* tips = new QFrame;
    tips->setObjectName("tipsCard");
    tips->setFixedWidth(290);
    auto* tipsLay = new QVBoxLayout(tips);
    tipsLay->setContentsMargins(20, 16, 20, 16);
    tipsLay->setSpacing(8);
    auto* tipsTitle = new QLabel("How to play");
    tipsTitle->setObjectName("tipsTitle");
    auto* tipsText = new QLabel(
        "1.  Click a game card<br>"
        "2.  Choose Human, Random or Smart AI<br>"
        "3.  Press <b>Play</b><br>"
        "<span style='color:#E0A100;'><b>Gold border</b></span> = the last move played");
    tipsText->setObjectName("tipsText");
    tipsText->setWordWrap(true);
    auto* course = new QLabel("CS213  \u00B7  Assignment 3  \u00B7  Section S33,34");
    course->setObjectName("courseLine");
    tipsLay->addWidget(tipsTitle);
    tipsLay->addWidget(tipsText);
    tipsLay->addWidget(course);
    side->addWidget(tips);
    side->addStretch();
    body->addLayout(side);

    root->addLayout(body);
    root->addStretch();

    connect(cardGroup, &QButtonGroup::idClicked, this, &MainWindow::selectGame);
    return page;
}

QWidget* MainWindow::buildGameCard(int index) {
    const GameInfo& info = gameInfo(index);

    auto* card = new QPushButton;
    card->setObjectName("gameCard");
    card->setCheckable(true);
    card->setCursor(Qt::PointingHandCursor);
    card->setToolTip(info.rules);
    card->setMinimumSize(160, 178);
    card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    auto* lay = new QVBoxLayout(card);
    lay->setContentsMargins(10, 14, 10, 12);
    lay->setSpacing(8);

    auto* icon = new GameIcon(info);
    lay->addWidget(icon, 0, Qt::AlignHCenter);

    auto* name = new QLabel(QString("%1. %2").arg(info.number).arg(info.title));
    name->setObjectName("cardTitle");
    name->setAlignment(Qt::AlignCenter);
    name->setWordWrap(true);
    name->setAttribute(Qt::WA_TransparentForMouseEvents);
    lay->addWidget(name);

    auto* badge = new QLabel(info.group ? "Group" : "Solo");
    badge->setObjectName(info.group ? "badgeGroup" : "badgeSolo");
    badge->setAlignment(Qt::AlignCenter);
    badge->setAttribute(Qt::WA_TransparentForMouseEvents);
    lay->addWidget(badge, 0, Qt::AlignHCenter);

    cardGroup->addButton(card, index);
    return card;
}

QWidget* MainWindow::buildPlayersPanel() {
    auto* panel = new QFrame;
    panel->setObjectName("playersPanel");

    auto* lay = new QVBoxLayout(panel);
    lay->setContentsMargins(20, 20, 20, 20);
    lay->setSpacing(10);

    // chosen game name + rules
    selectedTitle = new QLabel;
    selectedTitle->setObjectName("selectedTitle");
    selectedTitle->setWordWrap(true);
    selectedRules = new QLabel;
    selectedRules->setObjectName("selectedRules");
    selectedRules->setWordWrap(true);
    lay->addWidget(selectedTitle);
    lay->addWidget(selectedRules);
    lay->addSpacing(6);

    auto* title = new QLabel("Who's playing?");
    title->setObjectName("panelTitle");
    lay->addWidget(title);

    const char* kinds[3] = { "Human", "Random", "Smart AI" };
    for (int p = 0; p < 2; ++p) {
        // header: P1 badge + "Player 1"
        auto* head = new QHBoxLayout;
        head->setSpacing(10);
        auto* avatar = new QLabel(QString("P%1").arg(p + 1));
        avatar->setObjectName(p == 0 ? "avatar1" : "avatar2");
        avatar->setAlignment(Qt::AlignCenter);
        avatar->setFixedSize(34, 34);
        auto* label = new QLabel(QString("Player %1").arg(p + 1));
        label->setObjectName("panelLabel");
        head->addWidget(avatar);
        head->addWidget(label, 1);
        lay->addLayout(head);

        // three choice buttons under it
        auto* segment = new QFrame;
        segment->setObjectName("segment");
        auto* segLay = new QHBoxLayout(segment);
        segLay->setContentsMargins(0, 0, 0, 0);
        segLay->setSpacing(6);

        kindGroup[p] = new QButtonGroup(this);
        kindGroup[p]->setExclusive(true);
        for (int k = 0; k < 3; ++k) {
            auto* b = new QPushButton(kinds[k]);
            b->setObjectName("segmentButton");
            b->setCheckable(true);
            b->setCursor(Qt::PointingHandCursor);
            kindGroup[p]->addButton(b, k);
            segLay->addWidget(b);
        }
        // default: Player 1 = Human, Player 2 = Smart AI
        kindGroup[p]->button(p == 0 ? 0 : 2)->setChecked(true);
        lay->addWidget(segment);
        lay->addSpacing(4);
    }

    lay->addSpacing(6);
    playButton = new QPushButton("Play  ▶");
    playButton->setObjectName("playButton");
    playButton->setCursor(Qt::PointingHandCursor);
    connect(playButton, &QPushButton::clicked, this, &MainWindow::startSelectedGame);
    lay->addWidget(playButton);

    return panel;
}

void MainWindow::selectGame(int index) {
    selectedGame = index;
    const GameInfo& info = gameInfo(index);
    selectedTitle->setText(QString("%1. %2").arg(info.number).arg(info.title));
    selectedRules->setText(info.rules);
    sideStack->setCurrentWidget(playersPanel);   // show the players panel

    // games without a Smart AI: disable that option (switch to Random if it was chosen)
    for (int p = 0; p < 2; ++p) {
        QAbstractButton* ai = kindGroup[p]->button(2);
        ai->setEnabled(info.hasSmartAI);
        if (!info.hasSmartAI && ai->isChecked()) kindGroup[p]->button(1)->setChecked(true);
    }
}

void MainWindow::startSelectedGame() {
    if (selectedGame < 0) return;

    std::array<PlayerChoice, 2> choices;
    int kind[2] = { kindGroup[0]->checkedId(), kindGroup[1]->checkedId() };
    for (int p = 0; p < 2; ++p) {
        choices[p].kind = PlayerKind(kind[p]);
        bool sameKind = kind[0] == kind[1];
        switch (choices[p].kind) {
        case PlayerKind::Random:  choices[p].name = sameKind ? QString("Random Bot %1").arg(p + 1) : "Random Bot"; break;
        case PlayerKind::SmartAI: choices[p].name = sameKind ? QString("Smart AI %1").arg(p + 1) : "Smart AI"; break;
        default:                  choices[p].name = QString("Player %1").arg(p + 1);
        }
    }

    stack->setCurrentWidget(gamePage);
    gamePage->startGame(selectedGame, choices);
}
