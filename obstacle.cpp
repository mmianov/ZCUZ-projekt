#include "obstacle.h"
#include <Qt>
#include <qbrush.h>

/**
 * @brief Prepares the position of the Obstacle in the next frame.
 * @param deltaTime - time elapsed since last update
 * @return QPointF with coordinates of where the Obstacle would be
 */
QPointF Obstacle::prepareMove(float deltaTime){
    return QPointF(m_x, m_y);
}

/**
 * @brief Moves the Obstacle to specified coordinates
 * @param coordinates - QPointF with X and Y coordinates to move the Obstacle to
 *
 * @note This method is not implemented because currently there is no need for Obstacles to move. This might change in the future.
 */
void Obstacle::move(QPointF coordinates){}
