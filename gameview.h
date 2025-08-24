#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include "gamemodel.h"
#include "gameobjectobserver.h"


class GameView : public QGraphicsView {
public:
    GameView(QWidget *parent = nullptr);
    void render();
    void drawFrog();
    void drawCars();
    void drawObstacles();

    void addObserver(GameObjectObserver *observer);
    void removeObserver(GameObjectObserver *observer);
    void callObservers();

    void addFrogToScene(GameObjectObserver *frogObserver);
    void addObjectsToScene(std::list<GameObjectObserver*> carObservers);
    void addTextureToScene(std::vector<int> textureRenderCoordinates, QString textureFilename, bool rotate = false);
    // TODO addObstaclesToScene() oraz addBoostersToScene


private:
    QGraphicsScene m_scene;
};

#endif // GAME_VIEW_H

