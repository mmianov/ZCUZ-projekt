#include "frog.h"
#include "gameconfig.h"
#include <Qt>
#include <qbrush.h>
#include "gameobjectobserver.h"
#include <iostream>

Frog::Frog() {
    m_height = GameConfig::FROG_HEIGHT;
    m_width = GameConfig::FROG_WIDTH;
    m_lives = GameConfig::FROG_LIVES;
    m_speed = GameConfig::FROG_SPEED;

    m_x = GameConfig::FROG_STARTING_X;
    m_y = GameConfig::FROG_STARTING_Y;

    m_direction =  GameConfig::Direction::STILL;

    qDebug() << "Created frog at: " << m_x<<":"<<m_y;
}

QPointF Frog::prepareMove(float deltaTime){
    int temp_x = m_x;
    int temp_y = m_y;
    switch (m_direction) {
    case GameConfig::Direction::STILL:
         break;
    case GameConfig::Direction::UP :
        temp_y = m_y - m_speed*deltaTime; break;
    case GameConfig::Direction::DOWN :
        temp_y = m_y + m_speed*deltaTime; break;
    case GameConfig::Direction::LEFT :
        temp_x = m_x - m_speed*deltaTime; break;
    case GameConfig::Direction::RIGHT :
        temp_x = m_x + m_speed*deltaTime; break;
    }

    return QPointF(temp_x, temp_y);
}

// todo: change deltaTime to be double
void Frog::move(QPointF coordinates) {
    m_x = coordinates.x();
    m_y = coordinates.y();

    // reset the direction to STILL to prevent frog from "sliding effect"
    setDirection(GameConfig::Direction::STILL);
}



void Frog::attachObserver(GameObjectObserver* observer){
    list_observer.push_back(observer);
}

void Frog::detachObserver(GameObjectObserver* observer){
    list_observer.remove(observer);
}

void Frog::notify(){
    foreach (GameObjectObserver* observer, list_observer) {
        observer->update(m_x, m_x);
    }
}





