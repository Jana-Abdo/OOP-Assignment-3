#include "GameIcon.h"

#include <QPainter>
#include <QPainterPath>

GameIcon::GameIcon(const GameInfo& gameInfo, QWidget* parent) : QWidget(parent), info(gameInfo) {
    setFixedSize(84, 84);
    setAttribute(Qt::WA_TransparentForMouseEvents);   // clicks go to the card
}

void GameIcon::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // ---- gradient tile ----
    QLinearGradient g(0, 0, width(), height());
    g.setColorAt(0, info.colorA);
    g.setColorAt(1, info.colorB);
    p.setPen(Qt::NoPen);
    p.setBrush(g);
    p.drawRoundedRect(rect(), 18, 18);

    // ---- mini board ----
    const QStringList& rows = info.icon;
    if (rows.isEmpty()) return;
    int nRows = rows.size();
    int nCols = 0;
    for (const QString& r : rows) nCols = qMax(nCols, int(r.size()));

    const double margin = 10, gap = (nCols > 5 ? 2 : 3);
    double area = width() - 2 * margin;
    double cell = qMin((area - gap * (nCols - 1)) / nCols, (area - gap * (nRows - 1)) / nRows);
    double boardW = nCols * cell + (nCols - 1) * gap;
    double boardH = nRows * cell + (nRows - 1) * gap;
    double x0 = (width() - boardW) / 2, y0 = (height() - boardH) / 2;

    auto cellRect = [&](int r, int c) {
        return QRectF(x0 + c * (cell + gap), y0 + r * (cell + gap), cell, cell);
    };

    QFont f = font();
    f.setBold(true);
    f.setPixelSize(int(cell * 0.7));
    p.setFont(f);

    for (int r = 0; r < nRows; ++r) {
        for (int c = 0; c < rows[r].size(); ++c) {
            QChar ch = rows[r][c];
            if (ch == ' ') continue;                  // not part of the board
            QRectF rc = cellRect(r, c);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(255, 255, 255, 235));
            p.drawRoundedRect(rc, cell * 0.22, cell * 0.22);
            if (ch == '.') continue;                  // empty cell

            QColor color("#3A2E5C");
            if (ch == 'X') color = QColor("#E94B6A");
            else if (ch == 'O') color = QColor("#3C8DEB");
            else if (ch == 'x') { color = QColor("#E94B6A"); color.setAlpha(90); ch = 'X'; }
            p.setPen(color);
            p.drawText(rc, Qt::AlignCenter, QString(ch));
        }
    }

    // ---- winning line ----
    if (info.iconLine.size() == 4) {
        QPointF a = cellRect(info.iconLine[0], info.iconLine[1]).center();
        QPointF b = cellRect(info.iconLine[2], info.iconLine[3]).center();
        QPen pen(QColor("#F5B942"), 2.5, Qt::SolidLine, Qt::RoundCap);
        p.setPen(pen);
        p.drawLine(a, b);
    }
}
