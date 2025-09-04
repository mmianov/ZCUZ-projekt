#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include "gameobjectobserver.h"
#include <QGraphicsTextItem>
#include <QGraphicsProxyWidget>
#include <QPointer>


class GameView : public QGraphicsView {
public:
    GameView(QWidget *parent = nullptr);

    void updateLives(int lives);
    void updateLevel(int level);
    void showGameOverScreen(std::function<void()> restartCallback);

    void addFrogToScene(GameObjectObserver *frogObserver);
    void addObjectsToScene(std::list<GameObjectObserver*> objectObservers);
    void addTextureToScene(std::vector<int> textureRenderCoordinates, QString textureFilename, bool rotate = false);


private:
    QGraphicsTextItem * m_livesText;
    QGraphicsTextItem * m_levelText;
    QPointer<QGraphicsTextItem> m_gameOverText;
    QPointer<QGraphicsProxyWidget> m_restartButtonProxy;
    QGraphicsScene m_scene;

    void initLivesDisplay();
    void initLevelDisplay();

};

#endif // GAME_VIEW_H

