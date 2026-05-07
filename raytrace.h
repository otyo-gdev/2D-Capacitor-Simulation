#ifndef RAYTRACE_H_
#define RAYTRACE_H_

#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QVector3D>
#include <vector>
#include "physics.h"

class TerrainWidget : public QOpenGLWidget, protected QOpenGLFunctions {
public:
    TerrainWidget(const Grid &hm, QWidget *parent = nullptr);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    std::vector<std::vector<float>> heightmap;
    int N;
    float cameraRotX = 45.0f, cameraRotY = -45.0f, cameraDistance;
    QPoint lastMousePos;

    void drawTerrain();
    QVector3D calcNormal(int i, int j);
};


#endif // RAYTRACE_H_
