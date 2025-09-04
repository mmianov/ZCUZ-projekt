#ifndef BOOSTER_H
#define BOOSTER_H

#include "gameobject.h"
#include "gameconfig.h"

/**
 * @brief Class responsible for representing Booster objects in the game.
 */
class Booster : public GameObject
{
public:
    Booster(int x, int y, int width, int height, GameConfig::boosterType type)
        : GameObject(x, y, width, height), m_type(type) {}

    void move(QPointF coordinates) override;
    QPointF prepareMove(float deltaTime) override;
    bool getIfCurrentlyUsed() {return m_isCurrentlyUsed;}
    void setIfCurrentlyUsed(bool state){m_isCurrentlyUsed = state;}
    void setNewXPosition(int x) {m_x = x;}
    void setYPosition(int y){m_y = y;}
    void setType(GameConfig::boosterType type){m_type = type;}
    void setSize(int width, int height){m_width = width; m_height = height;}

    const GameConfig::boosterType getType(){return m_type;}

private:
    GameConfig::boosterType m_type;
    bool m_isCurrentlyUsed = false;
};

#endif // BOOSTER_H
