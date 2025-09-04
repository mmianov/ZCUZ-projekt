#include "gameobjectobserver.h"

QMap<QString, SpriteInfo> spriteMapper = {
    { "car_pink_left",  { ":/assets/city_cars_2.png", 0, 0, 53, 25 } },
    { "car_pink_right", { ":/assets/city_cars_2.png", 0, 25, 53, 20 } },
    { "car_blue_left", { ":/assets/city_cars_2.png", 0, 44, 53, 20 } },
    { "car_blue_right", { ":/assets/city_cars_2.png", 0, 63, 53, 20 } },
    { "car_dark_blue_left", { ":/assets/city_cars_2.png", 0, 83, 52, 20 } },
    { "car_dark_blue_right", { ":/assets/city_cars_2.png", 0, 102, 52, 20 } },
    { "car_green_left", { ":/assets/city_cars_2.png", 0, 122, 52, 20 } },
    { "car_green_right", { ":/assets/city_cars_2.png", 0, 142, 52, 20 } },
    { "frog", { ":/assets/Frog.png", 0, 20, 55, 48 } },
    { "obstacle_barrier", { ":/assets/city-pack.png", 400, 131, 16, 13 } },
    { "obstacle_cone", { ":/assets/city-pack.png", 497, 131, 14, 13 } },
    { "booster_slow", { ":/assets/Coin2.png", 0, 0, 34, 44 } },
    { "booster_heart", { ":/assets/heart.png", 0, 0, 32, 32 } },
    { "booster_lightning", { ":/assets/lightning.png", 0, 0, 32, 32 } },
    { "TODO",      { ":/xxx", 0, 0, 128, 256 } },
};



/**
 * @brief Updates X and Y position of the observed object.
 * @param x
 * @param y
 */
void GameObjectObserver::update(int x, int y){
    m_x = x;
    m_y = y;
}


/**
 * @brief Draws X and Y position of the observed object on the scene.
 */
void GameObjectObserver::draw(){
    setPos(m_x, m_y);

}


/**
 * @brief Sets sprite for the object according to specified information.
 * @param info - SpriteInfo struct with information about path to the sprite and how to crop the sprite.
 */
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
