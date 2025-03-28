#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include "gamemodel.h"

class GameView : public QGraphicsView {
public:
    GameView(GameModel *model, QWidget *parent = nullptr);
    void render();
    void drawFrog();
    void drawCars();
    void drawObstacles();

private:
    QGraphicsScene m_scene;
    GameModel *m_model;
};

#endif // GAME_VIEW_H
