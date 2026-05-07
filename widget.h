#ifndef WIDGET_H_
#define WIDGET_H_

#pragma once
#include <QWidget>
#include <QPushButton>
#include <vector>
#include "util.h"
#include "config.h"
#include "physics.h"
#include "raytrace.h"

class CapacitorWidget : public QWidget {
    Q_OBJECT
public:
    CapacitorWidget(int circleX, int circleY, int circleR, double V, int Nlines, QWidget *parent = nullptr);
    const Grid &getPhi() const;

public slots:
    void exportPotentialCSV();
    void exportEFieldCSV();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    int circleX, circleY, circleR;
    int rectX0, rectX1, rectY0, rectY1, rectWidth, rectHeight;
    double V;
    int Nlines;
    Grid phi;
    Mask fixed;
    std::vector<double> equipotentials;
};


#endif // WIDGET_H_
