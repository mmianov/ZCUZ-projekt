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


void CarManager::updateObjects(float deltaTime){
    foreach (Car *car, m_cars) {
        // Get the Car position that would be set after this update
        QPointF tempCarCoordinates = car->prepareMove(deltaTime);
        //qDebug() << tempCarCoordinates;
        // Check rules for handling the Car in given position to get its new position
        QPointF newCarPosition = GameModel::checkAndSetCarPosition(tempCarCoordinates);
        //qDebug() << newCarPosition;
        // move the Car to its new position
        car->move(newCarPosition);
       // qDebug() << "Car position: " << car->getX() << ", " << car->getY();
        // call observer
        //car->notify();
    }

}



void CarManager::initObservers(){
    foreach (Car *car, m_cars) {
        GameObjectObserver *carObserver = new GameObjectObserver(car->getX(), car->getY(), car->getWidth(), car->getWidth());

        bool goingLeft = (car->getDirection() == GameConfig::Direction::LEFT);
        QString spriteKey = GameUtils::getRandomCarSpriteKey(goingLeft);
        carObserver->setSprite(spriteMapper[spriteKey]);
        car->attachObserver(carObserver);
    }
}


// Get all Observers for Cars held my CarManager
std::list<GameObjectObserver*> CarManager::getCarObservers(){
    std::list<GameObjectObserver*> carObservers;
    foreach (Car *car, m_cars) {
        carObservers.push_back(car->getObserver());
    }
    return carObservers;
}


void CarManager::setCarsSpeed(int speed) {
    foreach (Car *car, m_cars) {
        // remember speed from before the change
        car->setTempSpeed(car->getSpeed());
        // change speed
        car->setSpeed(speed);
    }
}

void CarManager::restoreCarsSpeed(){
    foreach (Car *car, m_cars) {
        car->setSpeed(car->getTempSpeed());
    }
}

void CarManager::resetCarsSpeed(){
    foreach (Car *car, m_cars) {
        int carSpeed = GameUtils::getRandomValue(m_carsMinSpeed, m_carsMaxSpeed);
        car->setSpeed(carSpeed);
    }
}



// void CarManager::spawnAdditionalCar(int speed, GameConfig::Direction direction, int xSpawnPoint, int ySpawnPoint){
//     {
//         Car *car = new Car(xSpawnPoint, spawnPointYCoordinate - GameConfig::SPACE_BETWEEN_CARS,
//                            GameConfig::CAR_WIDTH,
//                            GameConfig::CAR_HEIGHT,
//                            carsLeftSpeed,
//                            GameConfig::Direction::LEFT);
//         m_cars.append(car);
//         qDebug() << "Car spawned: " << car->getX() << "," << car->getY() << ", direction RIGHT, speed " << car->getSpeed();
//     }
// }


// std::list<Car*> CarManager::getCars(){
//     std::list<Car*> cars;
//     foreach (Car *car, m_cars) {
//         cars.push_back(car);
//     }

//     // qDebug() << "rozmiar listy: " << cars.size();
//     return cars;
// }


/*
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

*/


/*
>>> Jak mogą wyglądać spawny?

Klasa MapGenerator będzie generować layout poziomu na początku, np:

[
  { "type": "Grass", "obstacles": 4, boosters: 0 },
  { "type": "Lane", "direction": "Right", "speed": 2.0 },
  { "type": "Lane", "direction": "Left",  "speed": 1.5 },
  { "type": "Grass", "obstacles": 2, boosters: 1 },
  { "type": "Lane", "direction": "Right", "speed": 2.2 },
  { "type": "Lane", "direction": "Left",  "speed": 2.0 },
  { "type": "Grass", "obstacles": 3, boosters: 0 },
  { "type": "Lane", "direction": "Right", "speed": 1.8 },
  { "type": "Lane", "direction": "Left",  "speed": 2.1 },
  { "type": "Grass", "obstacles": 0, boosters: 0 }
]

To będzie zaczytywane do "pamięci" gry jako m_mapLayout czy coś podobnego

Następnie każdy Manager podczas spawnu będzie to parsował i czytał swoje dane




*/


/*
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

 */
