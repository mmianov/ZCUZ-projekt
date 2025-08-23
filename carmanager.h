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



class CarManager : public GameObjectManager
{
public:
    CarManager();

    void spawnObjects() override;
    void updateObjects(float deltaTime) override;
    void readMapLayout() override;
    void initObservers() override;

    void setYCoordinateCarSpawnPoints(std::vector<int> spawnPoints) {m_carSpawnYCoordinates = spawnPoints;}

    const int getCarsSpeed(); // todo: cleanup unused methods
    const int getCarsLength();
    const int getCarsSpawnCount();
    std::list<Car*> getCars();
    std::list<GameObjectObserver*> getCarObservers();

    void setCarsSpawnCountRange(int carsMinSpawnCount, int carsMaxSpawnCount) {
        m_carsMinSpawnCount = carsMinSpawnCount;
        m_carsMaxSpawnCount = carsMaxSpawnCount;
    }
    void setCarsSpeedRange(int carsMinSpeed, int carsMaxSpeed){
        m_carsMinSpeed = carsMinSpeed;
        m_carsMaxSpeed = carsMaxSpeed;
    }
    void setCarsLength();

private:
    std::vector<int> m_carSpawnYCoordinates;
    int m_carsMinSpawnCount;
    int m_carsMaxSpawnCount;
    int m_carsMinSpeed;
    int m_carsMaxSpeed;
    int m_carsLength;
    //QList<LaneCarConfig> m_lanes;
    //std::vector<LaneConfig> m_lanes;
    QList<Car*> m_cars; // todo: chang em_lanes and m_cars to std::list



};

#endif // CARMANAGER_H
