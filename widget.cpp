#include "widget.h"
#include <QPainter>
#include <QKeyEvent>
#include <fstream>
#include <iostream>
#include <algorithm>

CapacitorWidget::CapacitorWidget(int circleX, int circleY, int circleR, double V, int Nlines, QWidget *parent)
    : QWidget(parent), circleX(circleX), circleY(circleY), circleR(circleR), V(V), Nlines(Nlines) {

    setFixedSize(WIDTH + 80, HEIGHT + 50);
    setFocusPolicy(Qt::StrongFocus);
    setFocus();

    phi.resize(HEIGHT, std::vector<double>(WIDTH, 0));
    fixed.resize(HEIGHT, std::vector<bool>(WIDTH, false));

    rectHeight = 8;
    rectWidth = 200;
    rectX0 = WIDTH / 2 - rectWidth / 2;
    rectX1 = rectX0 + rectWidth - 1;
    rectY0 = HEIGHT / 4;
    rectY1 = rectY0 + rectHeight - 1;

    add_rectangle(phi, fixed, rectX0, rectX1, rectY0, rectY1, -V);
    add_circle(phi, fixed, circleX, circleY, circleR, V);

    for (int i = 1; i <= Nlines; ++i)
        equipotentials.push_back(-V + (2.0 * V * i) / (Nlines + 1));

    solve_laplace(phi, fixed);
}

const Grid &CapacitorWidget::getPhi() const { return phi; }

void CapacitorWidget::exportPotentialCSV() {
    std::ofstream file("potential.csv");
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            file << phi[y][x];
            if (x < WIDTH - 1) file << ",";
        }
        file << "\n";
    }
    std::cout << "Potential CSV exported as potential.csv\n";
}

void CapacitorWidget::exportEFieldCSV() {
    std::ofstream file("efield.csv");
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            double ex, ey;
            if (x == 0) ex = -(phi[y][x+1] - phi[y][x]);
            else if (x == WIDTH - 1) ex = -(phi[y][x] - phi[y][x-1]);
            else ex = -(phi[y][x+1] - phi[y][x-1]) / 2.0;

            if (y == 0) ey = -(phi[y+1][x] - phi[y][x]);
            else if (y == HEIGHT - 1) ey = -(phi[y][x] - phi[y-1][x]);
            else ey = -(phi[y+1][x] - phi[y-1][x]) / 2.0;

            file << ex << ";" << ey;
            if (x < WIDTH - 1) file << ",";
        }
        file << "\n";
    }
    std::cout << "E-field CSV exported as efield.csv\n";
}

void CapacitorWidget::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            double norm_v = (phi[y][x] + V) / (2.0 * V);
            uint8_t r, g, b;
            voltage_to_rgb(norm_v, r, g, b);
            painter.setPen(QColor(r, g, b));
            painter.drawPoint(x, y);
        }
    }

    // Equipotential lines
    painter.setPen(Qt::black);
    for (double level : equipotentials) {
        for (int y = 1; y < HEIGHT - 1; ++y) {
            for (int x = 1; x < WIDTH - 1; ++x) {
                if (fixed[y][x]) continue;
                double fl = phi[y][x - 1], fr = phi[y][x + 1];
                double fu = phi[y - 1][x], fd = phi[y + 1][x];
                if ((level - fu) * (level - fd) < 0 || (level - fl) * (level - fr) < 0)
                    painter.drawPoint(x, y);
            }
        }
    }

    // Rectangle outline
    painter.setPen(Qt::black);
    painter.drawRect(rectX0, rectY0, rectWidth, rectHeight);

    // Colorbar
    int barX = WIDTH + 10, barY = 20, barW = 20, barH = HEIGHT - 40;
    for (int y = 0; y < barH; ++y) {
        double t = 1.0 - double(y) / barH;
        uint8_t r, g, b;
        voltage_to_rgb(t, r, g, b);
        painter.setPen(QColor(r, g, b));
        painter.drawLine(barX, barY + y, barX + barW, barY + y);
    }
    painter.setPen(Qt::black);
    painter.drawText(barX + barW + 5, barY + 10, QString::number(V, 'f', 1));
    painter.drawText(barX + barW + 5, barY + barH - 5, QString::number(-V, 'f', 1));
    painter.drawText(barX + barW + 5, barY + barH / 2 + 5, "0");
}

void CapacitorWidget::keyPressEvent(QKeyEvent *event) {
    int dx = 0, dy = 0;
    switch (event->key()) {
        case Qt::Key_Up: dy = -10; break;
        case Qt::Key_Down: dy = 10; break;
        case Qt::Key_Left: dx = -10; break;
        case Qt::Key_Right: dx = 10; break;
        default: QWidget::keyPressEvent(event); return;
    }

    circleX = std::clamp(circleX + dx, circleR, WIDTH - 1 - circleR);
    circleY = std::clamp(circleY + dy, circleR, HEIGHT - 1 - circleR);

    phi.assign(HEIGHT, std::vector<double>(WIDTH, 0));
    fixed.assign(HEIGHT, std::vector<bool>(WIDTH, false));

    add_rectangle(phi, fixed, rectX0, rectX1, rectY0, rectY1, -V);
    add_circle(phi, fixed, circleX, circleY, circleR, V);
    solve_laplace(phi, fixed);

    update();
}
