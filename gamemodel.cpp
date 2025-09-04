#include "gamemodel.h"
#include "car.h"
#include "frog.h"
#include "obstacle.h"
#include <QRectF>
#include "carmanager.h"
#include "obstaclemanager.h"
#include "boostermanager.h"



GameModel::GameModel() {
}

GameModel::~GameModel() {
}


/**
 * @brief Checks if the new Frog coordinates will collide with any of the cars
 *
 * @param tempFrogCoordinates - coordinates where the Frog wants to move
 * @param carManager - pointer to carManager object
 * @return true if Frog collides with any Car, false otherwise
 */
bool GameModel::checkFrogCarCollision(QPointF tempFrogCoordinates, CarManager* carManager){
    // check for collision with Cars
    foreach (Car* car, carManager->getCars()) {
        bool isCollision = checkRectCollision(
            tempFrogCoordinates.x(), tempFrogCoordinates.y(), GameConfig::FROG_WIDTH, GameConfig::FROG_HEIGHT,
            car->getX(), car->getY(), car->getWidth(), car->getHeight()
            );
        if(isCollision){
            return true;
        }
    }
    return false;
}


/**
 * @brief Checks if the new Frog coordinates will collide with any of the obstacles
 * @param tempFrogCoordinates - coordinates where the Frog wants to move
 * @param obstacleManager - pointer to obstacleManager object
 * @return true if Frog collides with any Obstacle, false otherwise
 */
bool GameModel::checkFrogObstacleCollision(QPointF tempFrogCoordinates, ObstacleManager* obstacleManager){
    foreach (Obstacle* obstacle, obstacleManager->getObstacles()) {
        bool isCollision = checkRectCollision(
            tempFrogCoordinates.x(), tempFrogCoordinates.y(), GameConfig::FROG_WIDTH, GameConfig::FROG_HEIGHT,
            obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight()
            );
        if(isCollision){
            return true;
        }
    }
    return false;
}


/**
 * @brief Checks if the new Frog coordinates will collide with any of the boosters. If so, it sets the flag on the Booster that
 * it is being currently used and moves it outside the map.
 * @param tempFrogCoordinates - coordinates where the Frog wants to move
 * @param boosterManager - pointer to carManager object
 */
void GameModel::checkFrogBoosterCollision(QPointF tempFrogCoordinates, BoosterManager* boosterManager){
    foreach (Booster* booster, boosterManager->getBoosters()) {
        bool isCollision = checkRectCollision(
            tempFrogCoordinates.x(), tempFrogCoordinates.y(), GameConfig::FROG_WIDTH, GameConfig::FROG_HEIGHT,
            booster->getX(), booster->getY(), booster->getWidth(), booster->getHeight()
            );
        if(isCollision){
            booster->setIfCurrentlyUsed(true);
            booster->move(QPointF(GameConfig::BOOSTER_HIDE_X, GameConfig::BOOSTER_HIDE_Y));
        }
    }
}



/**
 * @brief Checks Car position to determine its position in the next frame.
 * @param temp_coordinates - coordinates where the Car wants to move
 * @return QPointF object with x,y of the position to move the Car to
 */
QPointF GameModel::checkAndSetCarPosition(QPointF temp_coordinates){
    int x = temp_coordinates.x();
    int y = temp_coordinates.y();

    // if the car moves past the right boundary, wrap it to the left
    if (x > GameConfig::GAME_UNITS_WIDTH) {
        // move it slightly off-screen for smooth re-entry
        x = -GameConfig::CAR_WIDTH;
    }
    // if the car moves past the left boundary, wrap it to the right
    else if (x + GameConfig::CAR_WIDTH < 0) {
        x = GameConfig::GAME_UNITS_WIDTH;
    }

    return QPointF(x, y);
}


/**
 * @brief Checks for collision between two rectangles. Used for object collision detection.
 * @param xA
 * @param yA
 * @param widthA
 * @param heightA
 * @param xB
 * @param yB
 * @param widthB
 * @param heightB
 * @return true of collision, false otherwise
 */
bool GameModel::checkRectCollision(int xA, int yA, int widthA, int heightA,
                                  int xB, int yB, int widthB, int heightB) {
    return !(xA + widthA < xB ||      // A is to the left
             xB + widthB < xA ||      // A is to the right
             yA + heightA < yB ||     // A is above
             yB + heightB < yA);      // A is below
}





