#ifndef CARMANAGER_H
#define CARMANAGER_H

#include "gameobjectmanager.h"
#include "car.h"


struct LaneCarConfig {
    QString location;
    int count;
    int speed;
    QString direction;
};


/**
 * @brief Class responsible for managing Car objects, including spawning Cars and updating their values.
 */
class CarManager : public GameObjectManager
{
public:
    CarManager();

    void spawnObjects() override;
    void updateObjects(float deltaTime) override;
    void initObservers() override;

    void setYCoordinateCarSpawnPoints(std::vector<int> spawnPoints) {m_carSpawnYCoordinates = spawnPoints;}

    QList<Car*> getCars() {return m_cars;}
    std::list<GameObjectObserver*> getCarObservers();

    void setCarsSpawnCountRange(int carsMinSpawnCount, int carsMaxSpawnCount) {
        m_carsMinSpawnCount = carsMinSpawnCount;
        m_carsMaxSpawnCount = carsMaxSpawnCount;
    }
    void setCarsSpeedRange(int carsMinSpeed, int carsMaxSpeed){
        m_carsMinSpeed = carsMinSpeed;
        m_carsMaxSpeed = carsMaxSpeed;
    }

    void setCarsSpeed(int speed);
    void restoreCarsSpeed();
    void resetCarsSpeed();


private:
    std::vector<int> m_carSpawnYCoordinates;
    int m_carsMinSpawnCount;
    int m_carsMaxSpawnCount;
    int m_carsMinSpeed;
    int m_carsMaxSpeed;
    QList<Car*> m_cars;



};

#endif // CARMANAGER_H
