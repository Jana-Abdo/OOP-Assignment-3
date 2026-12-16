#pragma once
// Draws the small colored picture shown on each game card in the menu.

#include "GameSession.h"
#include <QWidget>

class GameIcon : public QWidget {
public:
    explicit GameIcon(const GameInfo& info, QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    const GameInfo& info;
};
