#ifndef BOOSTER_H
#define BOOSTER_H

#include "gameobject.h"
#include "gameconfig.h"

class Booster : public GameObject
{
public:
    Booster(int x, int y, int width, int height, GameConfig::boosterType type)
        : GameObject(x, y, width, height), m_type(type) {}

    void move(QPointF coordinates) override;
    QPointF prepareMove(float deltaTime) override;
    bool getIfCurrentlyUsed() {return m_isCurrentlyUsed;}
    void setIfCurrentlyUsed(bool state){m_isCurrentlyUsed = state;}

    const GameConfig::boosterType getType(){return m_type;}

private:
    GameConfig::boosterType m_type;
    bool m_isCurrentlyUsed = false;
};

#endif // BOOSTER_H
