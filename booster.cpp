#include "booster.h"

/**
 * @brief Prepares the position of the Booster in the next frame.
 * @param deltaTime - time elapsed since last update
 * @return QPointF with coordinates of where the Booster would be
 */
QPointF Booster::prepareMove(float deltaTime){
    return QPointF(m_x, m_y);
}

/**
 * @brief Moves the Booster to specified coordinates
 * @param coordinates - QPointF with X and Y coordinates to move the Booster to
 *
 * @note Calling this method notifies object observer about the changes.
 */
void Booster::move(QPointF coordinates){
    m_x = coordinates.x();
    m_y = coordinates.y();
    notify();
}
