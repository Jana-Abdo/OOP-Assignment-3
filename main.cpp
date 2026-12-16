// ============================================================================
//  main.cpp  (GUI version)
//  The old console main is kept as main_console.cpp and is NOT built here.
// ============================================================================

#include "MainWindow.h"
#include <QApplication>

static const char* APP_STYLE = R"(
    QWidget            { color: #2E2350; font-size: 14px; }

    /* ---- page backgrounds (soft peach -> lavender) ---- */
    #menuPage, #gamePage {
        background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 #FDEFE6, stop:0.5 #F4E7F3, stop:1 #E7E1FB);
    }
    QScrollArea, #menuContent { background: transparent; }

    /* ---- menu header ---- */
    #logo        { background: white; border-radius: 14px; font-size: 26px; font-weight: 900; }
    #menuTitle   { font-size: 32px; font-weight: 800; color: #2E2350; }
    #menuSubtitle{ font-size: 14px; color: #6E6487; }

    /* ---- game cards ---- */
    QPushButton#gameCard {
        background: white; border: 3px solid #F3EAF6; border-radius: 22px;
    }
    QPushButton#gameCard:hover   { border-color: #D9CCF5; }
    QPushButton#gameCard:checked { border-color: #6C4BD8; background: #FBF9FF; }
    #cardTitle   { font-size: 13px; font-weight: bold; color: #2E2350; background: transparent; }
    #badgeSolo   { background: #D6ECFF; color: #2F6FB5; border-radius: 9px; padding: 2px 14px;
                   font-size: 11px; font-weight: bold; }
    #badgeGroup  { background: #FFE6A3; color: #8A5A00; border-radius: 9px; padding: 2px 14px;
                   font-size: 11px; font-weight: bold; }

    /* ---- players panel (sky blue -> royal blue, from the palette) ---- */
    #playersPanel {
        border-radius: 22px;
        background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #00A5F7, stop:1 #0048AD);
    }
    #playersPanel QLabel { background: transparent; color: white; }
    #panelTitle  { font-size: 17px; font-weight: 800; }
    #playersPanel #selectedTitle { font-size: 20px; font-weight: 800; }
    #playersPanel #selectedRules { font-size: 13px; color: rgba(255,255,255,0.88); }
    #sideHint    { background: rgba(255,255,255,0.55); border: 2px dashed #D9CCF5; border-radius: 22px;
                   color: #8A7FA6; font-size: 15px; font-weight: bold; min-height: 380px; }
    #panelLabel  { font-size: 13px; font-weight: bold; }
    #playersPanel #avatar1 { background: #FFC300; color: #3A1D00; border-radius: 17px; font-weight: 900; font-size: 12px; }
    #playersPanel #avatar2 { background: #F24CC6; color: white;   border-radius: 17px; font-weight: 900; font-size: 12px; }
    #segment     { background: transparent; }
    QPushButton#segmentButton {
        background: rgba(255,255,255,0.10); color: white;
        border: 2px solid rgba(255,255,255,0.45); border-radius: 10px;
        padding: 7px 4px; font-size: 12px; font-weight: bold;
    }
    QPushButton#segmentButton:hover    { background: rgba(255,255,255,0.22); }
    QPushButton#segmentButton:checked  {
        border-color: white; color: #0048AD; background: white;
    }
    QPushButton#segmentButton:disabled { color: rgba(255,255,255,0.30); border-color: rgba(255,255,255,0.15); }
    QPushButton#playButton {
        border: none; border-radius: 14px; padding: 11px; font-size: 16px; font-weight: bold; color: #3A1D00;
        background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #FFD23F, stop:1 #FF9F1C);
    }
    QPushButton#playButton:hover    { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #FFDC66, stop:1 #FFB04A); }
    QPushButton#playButton:disabled { background: #B9B4C9; color: #F4F2F8; }

    /* ---- "how to play" card under the players panel ---- */
    #tipsCard   { background: white; border: 1px solid #EEE6F5; border-radius: 22px; }
    #tipsTitle  { font-size: 16px; font-weight: 800; color: #2E2350; }
    #tipsText   { font-size: 13px; color: #4B4166; line-height: 150%; }
    #courseLine { font-size: 12px; font-weight: bold; color: #8A7FA6; padding-top: 4px; }

    /* ---- game page ---- */
    #gameTitle   { font-size: 24px; font-weight: 800; color: #2E2350; }
    #rules       { font-size: 14px; color: #6E6487; }
    #banner QLabel { background: transparent; color: white; }
    #status      { font-size: 20px; font-weight: bold; }
    #hint        { font-size: 14px; }
    #info        { font-size: 16px; font-weight: bold; color: #2E2350; }
    #boardCard   { background: white; border-radius: 26px; border: 1px solid #EEE6F5; }

    QPushButton#flatButton {
        background: white; border: 1px solid #E6DDF0; border-radius: 12px;
        padding: 8px 16px; font-weight: bold; color: #2E2350;
    }
    QPushButton#flatButton:hover { background: #F4EEFC; }

    /* ---- result bar (right side) ---- */
    #resultPanel {
        border-radius: 22px;
        background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #6C4BD8, stop:1 #8A5CE6);
    }
    #resultPanel QLabel { background: transparent; color: white; }
    #resultSmall  { font-size: 12px; font-weight: bold; letter-spacing: 3px; color: rgba(255,255,255,0.75); }
    #resultTitle  { font-size: 24px; font-weight: 800; }
    #resultReason { font-size: 13px; color: rgba(255,255,255,0.92); }
    QPushButton#resultMenuButton {
        background: rgba(255,255,255,0.18); color: white; border: none; border-radius: 14px;
        padding: 10px; font-size: 14px; font-weight: bold;
    }
    QPushButton#resultMenuButton:hover { background: rgba(255,255,255,0.28); }

    /* ---- pickers & dialogs ---- */
    QComboBox {
        background: white; border: 1px solid #D9CCF5; border-radius: 10px; padding: 6px 12px; min-width: 70px;
    }
    QMessageBox { background: #FBF9FF; }
    QMessageBox QPushButton {
        background: white; border: 1px solid #D9CCF5; border-radius: 10px; padding: 7px 16px; min-width: 100px;
    }
    QMessageBox QPushButton:hover { background: #F4EEFC; }
)";

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyleSheet(APP_STYLE);

    MainWindow window;
    window.resize(1000, 760);
    window.show();

    return app.exec();
}
