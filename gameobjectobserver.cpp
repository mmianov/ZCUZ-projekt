#include "gameobjectobserver.h"

void GameObjectObserver::setColor(QColor color){
    m_color = color;
    setBrush(m_color);
}

void GameObjectObserver::update(int x, int y){
    m_x = x;
    m_y = y;
}


void GameObjectObserver::draw(){
    setPos(m_x, m_y);

}
