#ifndef FROG_H
#define FROG_H

#include <QGraphicsRectItem>
#include "gameconfig.h"
#include <QPointF>
#include "gameobject.h"
#include "gameobjectobserver.h"



class Frog : public GameObject
{
public:
    Frog();
    void move(QPointF coordinates) override;
    QPointF prepareMove(float deltaTime) override;

    const int getSpeed(){return m_speed;}
    const int getLives(){return m_lives;}
    const GameConfig::Direction getDirection(){return m_direction;}
    const GameConfig::frogState getState(){return m_state;}

    void setSpeed(int speed){m_speed = speed;}
    void setLives(int lives){m_lives = lives;}
    void setDirection(GameConfig::Direction direction){m_direction = direction;}
    void setState(GameConfig::frogState state){m_state = state;}

    void attachObserver(GameObjectObserver *observer);
    void detachObserver(GameObjectObserver *observer);
    void notify();

private:

    int m_speed;
    int m_lives;
    GameConfig::Direction m_direction;
    GameConfig::frogState m_state; // todo: handle this in game logic upon collisions
    std::list<GameObjectObserver *> list_observer;

};

#endif // FROG_H
