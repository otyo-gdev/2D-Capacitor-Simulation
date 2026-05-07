#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <iostream>
#include <omp.h>

#include "widget.h"
#include "physics.h"

int main(int argc, char *argv[]) {
    int circleX, circleY, circleR, Nlines;
    double V;

    std::cout << "Enter voltage magnitude V: ";
    std::cin >> V;
    std::cout << "Enter circle center x (0-" << WIDTH - 1 << "): ";
    std::cin >> circleX;
    std::cout << "Enter circle center y (0-" << HEIGHT - 1 << "): ";
    std::cin >> circleY;
    std::cout << "Enter circle radius (pixels): ";
    std::cin >> circleR;
    std::cout << "Enter number of equipotential lines: ";
    std::cin >> Nlines;

    omp_set_num_threads(8);

    QApplication app(argc, argv);

    QWidget window;
    QVBoxLayout *layout = new QVBoxLayout(&window);

    auto *capacitor = new CapacitorWidget(circleX, circleY, circleR, V, Nlines);
    auto *exportPotBtn = new QPushButton("Export Potential");
    auto *exportEBtn = new QPushButton("Export E-field");
    auto *view3DBtn = new QPushButton("3D View");

    layout->addWidget(capacitor);
    layout->addWidget(exportPotBtn, 0, Qt::AlignCenter);
    layout->addWidget(exportEBtn, 0, Qt::AlignCenter);
    layout->addWidget(view3DBtn, 0, Qt::AlignCenter);

    QObject::connect(exportPotBtn, &QPushButton::clicked, capacitor, &CapacitorWidget::exportPotentialCSV);
    QObject::connect(exportEBtn, &QPushButton::clicked, capacitor, &CapacitorWidget::exportEFieldCSV);
    QObject::connect(view3DBtn, &QPushButton::clicked, [=]() {
        auto *terrain = new TerrainWidget(capacitor->getPhi());
        terrain->setWindowTitle("3D Potential Surface");
        terrain->resize(800, 800);
        terrain->show();
    });

    window.setWindowTitle("Two-Plate Capacitor Laplace Solver");
    window.show();

    return app.exec();
}
