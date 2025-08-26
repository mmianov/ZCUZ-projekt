#include "booster.h"

QPointF Booster::prepareMove(float deltaTime){
    return QPointF(m_x, m_y);
}

void Booster::move(QPointF coordinates){
    m_x = coordinates.x();
    m_y = coordinates.y();
    notify();
}
