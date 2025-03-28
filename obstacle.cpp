#include "obstacle.h"
#include <Qt>
#include <qbrush.h>

QList<Obstacle*> Obstacle::s_obstacleManager;

QPointF Obstacle::prepareMove(float deltaTime){
    return QPointF(m_x, m_y);
}

void Obstacle::move(QPointF coordinates){}
