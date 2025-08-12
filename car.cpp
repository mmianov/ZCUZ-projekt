#include "car.h"
#include <Qt>
#include <qbrush.h>

QList<Car*> Car::s_carsManager;

QPointF Car::prepareMove(float deltaTime){
    int direction = (m_direction == GameConfig::Direction::LEFT) ? -1 : 1;
    return QPointF(m_x + m_speed*deltaTime*direction, m_y);
}

void Car::move(QPointF coordinates){
    m_x = coordinates.x();
    m_y = coordinates.y();
    notify();
}







