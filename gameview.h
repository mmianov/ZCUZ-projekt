#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include "gameobjectobserver.h"


class GameView : public QGraphicsView {
public:
    GameView(QWidget *parent = nullptr);

    void updateLives(int lives);
    void updateLevel(int level);

    void addFrogToScene(GameObjectObserver *frogObserver);
    void addObjectsToScene(std::list<GameObjectObserver*> objectObservers);
    void addTextureToScene(std::vector<int> textureRenderCoordinates, QString textureFilename, bool rotate = false);


private:
    QGraphicsTextItem * m_livesText;
    QGraphicsTextItem * m_levelText;
    QGraphicsScene m_scene;

    void initLivesDisplay();
    void initLevelDisplay();
};

#endif // GAME_VIEW_H

