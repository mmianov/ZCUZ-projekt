#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include "gamemodel.h"
#include "gameobjectobserver.h"

class GameView : public QGraphicsView {
public:
    GameView(GameModel *model, QWidget *parent = nullptr);
    void render();
    void drawFrog();
    void drawCars();
    void drawObstacles();

    void addObserver(GameObjectObserver *observer);
    void removeObserver(GameObjectObserver *observer);
    void callObservers();


private:
    QGraphicsScene m_scene;
    GameModel *m_model;
    std::list<GameObjectObserver *> l_observers;
};

#endif // GAME_VIEW_H

