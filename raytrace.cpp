#include "raytrace.h"
#include <QMatrix4x4>
#include <QMouseEvent>
#include <GL/gl.h>

TerrainWidget::TerrainWidget(const Grid &hm, QWidget *parent)
    : QOpenGLWidget(parent) {
    int H = hm.size(), W = hm[0].size();
    heightmap.resize(H, std::vector<float>(W));
    for (int y=0; y<H; ++y) for (int x=0; x<W; ++x) heightmap[y][x] = static_cast<float>(hm[y][x]);
    N = heightmap.size();
    setMinimumSize(600, 600);
    cameraDistance = N * 1.5f;
}

void TerrainWidget::initializeGL() {
    initializeOpenGLFunctions();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    GLfloat lightPos[] = {-1.0f, -1.0f, 2.0f, 0.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
}

void TerrainWidget::resizeGL(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect = float(w) / float(h ? h : 1);
    QMatrix4x4 proj;
    proj.perspective(45.0f, aspect, 0.1f, 1000.0f);
    glLoadMatrixf(proj.constData());
    glMatrixMode(GL_MODELVIEW);
}

void TerrainWidget::paintGL() {
    glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0, 0, -cameraDistance);
    glRotatef(cameraRotX, 1, 0, 0);
    glRotatef(cameraRotY, 0, 1, 0);
    glTranslatef(-N/2.0f, -N/2.0f, 0);
    drawTerrain();
}

void TerrainWidget::mousePressEvent(QMouseEvent *event) { lastMousePos = event->pos(); }

void TerrainWidget::mouseMoveEvent(QMouseEvent *event) {
    int dx = event->x() - lastMousePos.x();
    int dy = event->y() - lastMousePos.y();
    if (event->buttons() & Qt::LeftButton) {
        cameraRotX += dy * 0.5f;
        cameraRotY += dx * 0.5f;
        update();
    }
    lastMousePos = event->pos();
}

void TerrainWidget::wheelEvent(QWheelEvent *event) {
    cameraDistance -= event->angleDelta().y() / 120.0f;
    if (cameraDistance < 1.0f) cameraDistance = 1.0f;
    if (cameraDistance > 1000.0f) cameraDistance = 1000.0f;
    update();
}

void TerrainWidget::drawTerrain() {
    glColor3f(0.3f, 0.8f, 0.3f);
    for (int i = 0; i < N - 1; ++i) {
        glBegin(GL_TRIANGLE_STRIP);
        for (int j = 0; j < N; ++j) {
            float z1 = heightmap[i][j];
            QVector3D n1 = calcNormal(i, j);
            glNormal3f(n1.x(), n1.y(), n1.z());
            glVertex3f(i, j, z1);

            float z2 = heightmap[i + 1][j];
            QVector3D n2 = calcNormal(i + 1, j);
            glNormal3f(n2.x(), n2.y(), n2.z());
            glVertex3f(i + 1, j, z2);
        }
        glEnd();
    }
}

QVector3D TerrainWidget::calcNormal(int i, int j) {
    float left = (i > 0) ? heightmap[i - 1][j] : heightmap[i][j];
    float right = (i < N - 1) ? heightmap[i + 1][j] : heightmap[i][j];
    float down = (j > 0) ? heightmap[i][j - 1] : heightmap[i][j];
    float up = (j < N - 1) ? heightmap[i][j + 1] : heightmap[i][j];
    QVector3D n(-(right - left) / 2.0f, -(up - down) / 2.0f, 1.0f);
    return n.normalized();
}
