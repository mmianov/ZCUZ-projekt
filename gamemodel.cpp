#include "gamemodel.h"
#include "car.h"
#include "frog.h"
#include "obstacle.h"
#include <QRectF>
#include "gameobjectobserver.h"
#include "carmanager.h"
#include "obstaclemanager.h"
#include "boostermanager.h"


// UPDATE: GameModel wil be the main logic of the game, as in where things can move etc, BUT
// will not be doing the moving itself, it will be delegated to managers


GameModel::GameModel() {
    // Spawn necessary game objects

    // m_frog = new Frog();
    // GameObjectObserver *frogObserver = new GameObjectObserver(m_frog->getWidth(), m_frog->getHeight());
    // m_frog->attachObserver(frogObserver);




    // // jak przekazać observera do gameview?
    // // może GameModel powinien przekazywać go GameView podczas inicjalizacji wszystkich obserwatorów? Ale jak?
    // // może zacząć od przebudowy klasy GameModel? Rozbić ją np na Game (gdzie będą same instancje) i na GameMap, na CarManager,
    // // ObstacleManager, BoosterManager


    // // GameView posiada pole l_observers -> dodajemy mu observerów -> on ich calluje potem



    // spawnCars(2);
    // spawnObstacles(3);
    // todo: once Booster class implemented, add boosters here

}


// todo Cleanup
GameModel::~GameModel() {
    // // Delete frog
    // delete m_frog;

    // // Delete all Obstacles
    // foreach (Obstacle* obstacle, Obstacle::s_obstacleManager) {
    //     delete obstacle;
    // }
    // // Clear the list after deleting
    // Obstacle::s_obstacleManager.clear();

    // // Delete all cars
    // foreach (Car* car, Car::s_carsManager) {
    //     delete car;
    // }
    // // Clear the list after deleting
    // Car::s_carsManager.clear(); // Clear the list after deleting
}

// Spawning methods

void GameModel::spawnObstacles(int n) {
    // For now, manual spawns
    // Obstacle *obstacle1 = new Obstacle(50, 150, 30, 30, GameConfig::obstacleType::BIN);
    // Obstacle *obstacle2 = new Obstacle(120, 180, 30, 30, GameConfig::obstacleType::BIN);
    // Obstacle *obstacle3 = new Obstacle(230, 180, 30, 30, GameConfig::obstacleType::BIN);

    // Obstacle::s_obstacleManager.append(obstacle1);
    // Obstacle::s_obstacleManager.append(obstacle2);
    // Obstacle::s_obstacleManager.append(obstacle3);

}


// void GameModel::spawnCars(int n){
//     // For now, manual spawns
//     Car *car1 = new Car(-50 , 100,
//                         GameConfig::CAR_WIDTH,
//                         GameConfig::CAR_HEIGHT,
//                         GameConfig::CAR_SPEED,
//                         GameConfig::Direction::RIGHT);

//     Car *car2 = new Car(-50 , 150,
//                         GameConfig::CAR_WIDTH,
//                         GameConfig::CAR_HEIGHT,
//                         GameConfig::CAR_SPEED,
//                         GameConfig::Direction::LEFT);

//     Car::s_carsManager.append(car1);
//     Car::s_carsManager.append(car2);

// }


// Main update called from GameController
void GameModel::update(float deltaTime) {
    // updateFrog(deltaTime);
    // updateCars(deltaTime);

}


void GameModel::updateFrog(Frog *frog, float deltaTime){
    // Get coordinates of the Frog after the player had moved
    // QPointF tempFrogCoordinates = frog->prepareMove(deltaTime);

    // // Check Frog for collisions with Cars
    // if(checkFrogCarCollision(tempFrogCoordinates)){
    //     // If hit, move Frog to the starting position (at least for now)
    //     frog->move(QPointF(
    //         GameConfig::FROG_STARTING_X,
    //         GameConfig::FROG_STARTING_Y));
    // }

    // // Check if the new Frog position collides with any Obstacles
    // else if(!checkObstacleCollision(tempFrogCoordinates)){
    //     // If no Obstacles in the way, move Frog
    //     frog->move(tempFrogCoordinates);
    // }

}

void GameModel::updateCars(float deltaTime) {
    // foreach (Car *car, Car::s_carsManager) {
    //     // Get the Car position that would be set after this update
    //     QPointF tempCarCoordinates = car->prepareMove(deltaTime);
    //     // Check rules for handling the Car in given position to get its new position
    //     QPointF newCarPosition = checkAndSetCarPosition(tempCarCoordinates);
    //     // move the Car to its new position
    //     car->move(newCarPosition);
    // }

}

void GameModel::setFrogDirection(GameConfig::Direction direction){
    m_frog->setDirection(direction);
}


// // Checks if the new Frog coordinates will collide with any of the obstacles
// bool GameModel::checkObstacleCollision(Frog *frog, QPointF tempCoordinates){
//     // check for collision with Obstacles
//     foreach (Obstacle* obstacle, Obstacle::s_obstacleManager) {
//        bool isCollision = checkRectCollision(
//             tempCoordinates.x(), tempCoordinates.y(), frog->getWidth(), frog->getHeight(),
//             obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight()
//             );
//         if(isCollision){
//             return true;
//         }
//     }
//     return false;
// }


// Checks if the new Frog coordinates will collide with any of the cars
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

void GameModel::checkFrogBoosterCollision(QPointF tempFrogCoordinates, BoosterManager* boosterManager){
    foreach (Booster* booster, boosterManager->getBoosters()) {
        bool isCollision = checkRectCollision(
            tempFrogCoordinates.x(), tempFrogCoordinates.y(), GameConfig::FROG_WIDTH, GameConfig::FROG_HEIGHT,
            booster->getX(), booster->getY(), booster->getWidth(), booster->getHeight()
            );
        if(isCollision){
            booster->setIfCurrentlyUsed(true);
            booster->move(QPointF(GameConfig::BOOSTER_HIDE_X, GameConfig::BOOSTER_HIDE_Y));
            //qDebug() << "booster moved";
        }
    }
}





// // Checks if the new Frog coordinates will collide with any of the cars
// bool GameModel::checkCarCollision(QPointF tempCoordinates){
//     // check for collision with Cars
//     foreach (Car* car, Car::s_carsManager) {
//         bool isCollision = checkRectCollision(
//             tempCoordinates.x(), tempCoordinates.y(), m_frog->getWidth(), m_frog->getHeight(),
//             car->getX(), car->getY(), car->getWidth(), car->getHeight()
//             );
//         if(isCollision){
//             return true;
//         }
//     }
//     return false;
// }


QPointF GameModel::checkAndSetCarPosition(QPointF temp_coordinates){
    int x = temp_coordinates.x();
    int y = temp_coordinates.y();

    // If the car moves past the right boundary, wrap it to the left
    if (x > GameConfig::GAME_UNITS_WIDTH) {
        // Move it slightly off-screen for smooth re-entry
        x = -GameConfig::CAR_WIDTH;
    }
    // If the car moves past the left boundary, wrap it to the right
    else if (x + GameConfig::CAR_WIDTH < 0) {
        x = GameConfig::GAME_UNITS_WIDTH;
    }

    return QPointF(x, y);
}


bool GameModel::checkRectCollision(int xA, int yA, int widthA, int heightA,
                                  int xB, int yB, int widthB, int heightB) {
    return !(xA + widthA < xB ||      // A is to the left
             xB + widthB < xA ||      // A is to the right
             yA + heightA < yB ||     // A is above
             yB + heightB < yA);      // A is below
}

Frog* GameModel::getFrog() {return m_frog;}




/* LEGACY
 *
 *
 * #include "gamemodel.h"
#include "car.h"
#include "frog.h"
#include "obstacle.h"
#include <QRectF>
#include "gameobjectobserver.h"

// UPDATE: GameModel wil be the main logic of the game, as in where things can move etc, BUT
// will not be doing the moving itself, it will be delegated to managers


GameModel::GameModel() {
    // Spawn necessary game objects

    m_frog = new Frog();
    GameObjectObserver *frogObserver = new GameObjectObserver(m_frog->getWidth(), m_frog->getHeight());
    m_frog->attachObserver(frogObserver);




    // jak przekazać observera do gameview?
    // może GameModel powinien przekazywać go GameView podczas inicjalizacji wszystkich obserwatorów? Ale jak?
    // może zacząć od przebudowy klasy GameModel? Rozbić ją np na Game (gdzie będą same instancje) i na GameMap, na CarManager,
    // ObstacleManager, BoosterManager


    // GameView posiada pole l_observers -> dodajemy mu observerów -> on ich calluje potem



    spawnCars(2);
    spawnObstacles(3);
    // todo: once Booster class implemented, add boosters here

}

GameModel::~GameModel() {
    // Delete frog
    delete m_frog;

    // Delete all Obstacles
    foreach (Obstacle* obstacle, Obstacle::s_obstacleManager) {
        delete obstacle;
    }
    // Clear the list after deleting
    Obstacle::s_obstacleManager.clear();

    // Delete all cars
    foreach (Car* car, Car::s_carsManager) {
        delete car;
    }
    // Clear the list after deleting
    Car::s_carsManager.clear(); // Clear the list after deleting
}

// Spawning methods

void GameModel::spawnObstacles(int n) {
    // For now, manual spawns
    Obstacle *obstacle1 = new Obstacle(50, 150, 30, 30, GameConfig::obstacleType::BIN);
    Obstacle *obstacle2 = new Obstacle(120, 180, 30, 30, GameConfig::obstacleType::BIN);
    Obstacle *obstacle3 = new Obstacle(230, 180, 30, 30, GameConfig::obstacleType::BIN);

    Obstacle::s_obstacleManager.append(obstacle1);
    Obstacle::s_obstacleManager.append(obstacle2);
    Obstacle::s_obstacleManager.append(obstacle3);

}


void GameModel::spawnCars(int n){
    // For now, manual spawns
    Car *car1 = new Car(-50 , 100,
                        GameConfig::CAR_WIDTH,
                        GameConfig::CAR_HEIGHT,
                        GameConfig::CAR_SPEED,
                        GameConfig::Direction::RIGHT);

    Car *car2 = new Car(-50 , 150,
                        GameConfig::CAR_WIDTH,
                        GameConfig::CAR_HEIGHT,
                        GameConfig::CAR_SPEED,
                        GameConfig::Direction::LEFT);

    Car::s_carsManager.append(car1);
    Car::s_carsManager.append(car2);

}


// Main update called from GameController
void GameModel::update(float deltaTime) {
    updateFrog(deltaTime);
    updateCars(deltaTime);

}


void GameModel::updateFrog(float deltaTime){
    // Get coordinates of the Frog after the player had moved
    QPointF tempFrogCoordinates = m_frog->prepareMove(deltaTime);

    // Check Frog for collisions with Cars
    if(checkCarCollision(tempFrogCoordinates)){
        // If hit, move Frog to the starting position (at least for now)
        m_frog->move(QPointF(
            GameConfig::FROG_STARTING_X,
            GameConfig::FROG_STARTING_Y));
    }

    // Check if the new Frog position collides with any Obstacles
    else if(!checkObstacleCollision(tempFrogCoordinates)){
        // If no Obstacles in the way, move Frog
        m_frog->move(tempFrogCoordinates);
    }

}

void GameModel::updateCars(float deltaTime) {
    foreach (Car *car, Car::s_carsManager) {
        // Get the Car position that would be set after this update
        QPointF tempCarCoordinates = car->prepareMove(deltaTime);
        // Check rules for handling the Car in given position to get its new position
        QPointF newCarPosition = checkAndSetCarPosition(tempCarCoordinates);
        // move the Car to its new position
        car->move(newCarPosition);
    }

}

void GameModel::setFrogDirection(GameConfig::Direction direction){
    m_frog->setDirection(direction);
}


// Checks if the new Frog coordinates will collide with any of the obstacles
bool GameModel::checkObstacleCollision(QPointF tempCoordinates){
    // check for collision with Obstacles
    foreach (Obstacle* obstacle, Obstacle::s_obstacleManager) {
       bool isCollision = checkRectCollision(
            tempCoordinates.x(), tempCoordinates.y(), m_frog->getWidth(), m_frog->getHeight(),
            obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight()
            );
        if(isCollision){
            return true;
        }
    }
    return false;
}


// Checks if the new Frog coordinates will collide with any of the cars
bool GameModel::checkCarCollision(QPointF tempCoordinates){
    // check for collision with Cars
    foreach (Car* car, Car::s_carsManager) {
        bool isCollision = checkRectCollision(
            tempCoordinates.x(), tempCoordinates.y(), m_frog->getWidth(), m_frog->getHeight(),
            car->getX(), car->getY(), car->getWidth(), car->getHeight()
            );
        if(isCollision){
            return true;
        }
    }
    return false;
}


QPointF GameModel::checkAndSetCarPosition(QPointF temp_coordinates){
    int x = temp_coordinates.x();
    int y = temp_coordinates.y();

    // If the car moves past the right boundary, wrap it to the left
    if (x > GameConfig::GAME_UNITS_WIDTH) {
        // Move it slightly off-screen for smooth re-entry
        x = -GameConfig::CAR_WIDTH;
    }
    // If the car moves past the left boundary, wrap it to the right
    else if (x + GameConfig::CAR_WIDTH < 0) {
        x = GameConfig::GAME_UNITS_WIDTH;
    }

    return QPointF(x, y);
}


bool GameModel::checkRectCollision(int xA, int yA, int widthA, int heightA,
                                  int xB, int yB, int widthB, int heightB) {
    return !(xA + widthA < xB ||      // A is to the left
             xB + widthB < xA ||      // A is to the right
             yA + heightA < yB ||     // A is above
             yB + heightB < yA);      // A is below
}

Frog* GameModel::getFrog() {return m_frog;}




*/

