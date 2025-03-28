#ifndef OBSTACLE_H
#define OBSTACLE_H
#include <QGraphicsRectItem>
#include "gameobject.h"
#include "gameconfig.h"

class Obstacle : public GameObject
{
public:
    Obstacle(int x, int y, int width, int height, GameConfig::obstacleType type)
        : GameObject(x, y, width, height), m_type(type) {}

    void move(QPointF coordinates) override;
    QPointF prepareMove(float deltaTime) override;

    static QList<Obstacle*> s_obstacleManager;
    const GameConfig::obstacleType getType(){return m_type;}

private:
    GameConfig::obstacleType m_type;
};


#endif // OBSTACLE_H
