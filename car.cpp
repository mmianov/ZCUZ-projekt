#include "car.h"
#include <Qt>
#include <qbrush.h>

/**
 * @brief Prepares the position of the car in the next frame.
 * @param deltaTime - time elapsed since last update
 * @return QPointF with coordinates of where the car would be
 */
QPointF Car::prepareMove(float deltaTime){
    int direction = (m_direction == GameConfig::Direction::LEFT) ? -1 : 1;
    return QPointF(m_x + m_speed*deltaTime*direction, m_y);
}

/**
 * @brief Moves the car to specified coordinates
 * @param coordinates - QPointF with X and Y coordinates to move the Car to
 *
 * @note Calling this method notifies object observer about the changes.
 */
void Car::move(QPointF coordinates){
    m_x = coordinates.x();
    m_y = coordinates.y();
    notify();
}







