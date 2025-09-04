#include "carmanager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

#include "car.h"
#include "gameconfig.h"
#include "gamemodel.h"
#include "gameutils.h"

CarManager::CarManager() {
}


/**
 * @brief Spawns Car object according to defined max and min values.
 *
 * Cars going left and right each get a random spawn count and speed, according to configuration. They are spawned on random X positions
 * with Y coordinates defined in configuration file (as Road). Spawned Cars are appended to m_cars vector.
 *
 */
void CarManager::spawnObjects(){

    foreach (int spawnPointYCoordinate, m_carSpawnYCoordinates) {

        int carsLeft = GameUtils::getRandomValue(m_carsMinSpawnCount, m_carsMaxSpawnCount);
        int carsRight = GameUtils::getRandomValue(m_carsMinSpawnCount, m_carsMaxSpawnCount);
        int carsLeftSpeed = GameUtils::getRandomValue(m_carsMinSpeed, m_carsMaxSpeed);
        int carsRightSpeed = GameUtils::getRandomValue(m_carsMinSpeed, m_carsMaxSpeed);

        std::vector<int> xSpawnPointsRight = GameUtils::getRandomXCarCoordinate(GameConfig::GAME_UNITS_WIDTH, carsRight, GameConfig::CAR_WIDTH);

        foreach (int xSpawnPoint, xSpawnPointsRight) {
            Car *car = new Car(xSpawnPoint, spawnPointYCoordinate,
                               GameConfig::CAR_WIDTH,
                               GameConfig::CAR_HEIGHT,
                               carsRightSpeed,
                               GameConfig::Direction::RIGHT);
            m_cars.append(car);
            qDebug() << "Car spawned: " << car->getX() << "," << car->getY() << ", direction RIGHT, speed " << car->getSpeed();
        }

        std::vector<int> xSpawnPointsLeft = GameUtils::getRandomXCarCoordinate(GameConfig::GAME_UNITS_WIDTH, carsLeft, GameConfig::CAR_WIDTH);

        foreach (int xSpawnPoint, xSpawnPointsLeft) {
            Car *car = new Car(xSpawnPoint, spawnPointYCoordinate - GameConfig::SPACE_BETWEEN_CARS,
                               GameConfig::CAR_WIDTH,
                               GameConfig::CAR_HEIGHT,
                               carsLeftSpeed,
                               GameConfig::Direction::LEFT);
            m_cars.append(car);
            qDebug() << "Car spawned: " << car->getX() << "," << car->getY() << ", direction RIGHT, speed " << car->getSpeed();
        }
    }

    qDebug() << "[*] carManager.spawnObjects() finished";
}


/**
 * @brief Updates the position of each Car object
 * @param deltaTime - time elapsed since last update
 */
void CarManager::updateObjects(float deltaTime){
    foreach (Car *car, m_cars) {
        QPointF tempCarCoordinates = car->prepareMove(deltaTime);
        QPointF newCarPosition = GameModel::checkAndSetCarPosition(tempCarCoordinates);
        car->move(newCarPosition);
    }

}


/**
 * @brief Initializes observers for Car objects.
 */
void CarManager::initObservers(){
    foreach (Car *car, m_cars) {
        GameObjectObserver *carObserver = new GameObjectObserver(car->getX(), car->getY(), car->getWidth(), car->getWidth());

        bool goingLeft = (car->getDirection() == GameConfig::Direction::LEFT);
        QString spriteKey = GameUtils::getRandomCarSpriteKey(goingLeft);
        carObserver->setSprite(spriteMapper[spriteKey]);
        car->attachObserver(carObserver);
    }
}


/**
 * @brief Gets observers from all the Cars in m_cars.
 * @return
 */
std::list<GameObjectObserver*> CarManager::getCarObservers(){
    std::list<GameObjectObserver*> carObservers;
    foreach (Car *car, m_cars) {
        carObservers.push_back(car->getObserver());
    }
    return carObservers;
}


/**
 * @brief Sets speed for Car objects.
 * @param speed - speed to set the Car speed to.
 *
 * @note tempSpeed is here so that the Car can go back to its previous speed after slow-down booster effect.
 */
void CarManager::setCarsSpeed(int speed) {
    foreach (Car *car, m_cars) {
        // remember speed from before the change
        car->setTempSpeed(car->getSpeed());
        // change speed
        car->setSpeed(speed);
    }
}

/**
 * @brief Restores speed of each Car object to the value set in tempSpeed
 */
void CarManager::restoreCarsSpeed(){
    foreach (Car *car, m_cars) {
        car->setSpeed(car->getTempSpeed());
    }
}

/**
 * @brief Sets speed of each Car to random value from configuration range.
 */
void CarManager::resetCarsSpeed(){
    foreach (Car *car, m_cars) {
        int carSpeed = GameUtils::getRandomValue(m_carsMinSpeed, m_carsMaxSpeed);
        car->setSpeed(carSpeed);
    }
}


