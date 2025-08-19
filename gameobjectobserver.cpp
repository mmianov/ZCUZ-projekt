#include "gameobjectobserver.h"


QMap<QString, SpriteInfo> spriteMapper = {
    { "car_pink_left",  { ":/assets/city_cars_2.png", 0, 0, 53, 25 } },
    { "car_pink_right", { ":/assets/city_cars_2.png", 0, 25, 53, 20 } },
    { "car_blue_left", { ":/assets/city_cars_2.png", 0, 1, 64, 32 } },
    { "frog_idle",     { ":/sprites/frog.png", 0, 0, 32, 32 } },
    { "frog_jump",     { ":/sprites/frog.png", 1, 0, 32, 32 } },
    { "tree_big",      { ":/sprites/trees.png", 0, 0, 128, 256 } }
};



void GameObjectObserver::setColor(QColor color){
    m_color = color;
    //setBrush(m_color);
}

void GameObjectObserver::update(int x, int y){
    m_x = x;
    m_y = y;
}


void GameObjectObserver::draw(){
    setPos(m_x, m_y);

}


//


void GameObjectObserver::setSprite(const SpriteInfo &info){
    QPixmap spriteSheet(info.spriteSheetPath);


    QPixmap cropped = spriteSheet.copy(
        info.xIndex,
        info.yIndex,
        info.spriteWidth,
        info.spriteHeight
        );

    QPixmap scaled = cropped.scaled(
        m_width, m_height,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        );

    setPixmap(scaled);
}
