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

    const int getCarsSpeed();
    const int getCarsLength();
    const int getCarsSpawnCount();
    std::list<Car*> getCars();
    std::list<GameObjectObserver*> getCarObservers();

    void setCarsSpeed();
    void setCarsLength();
    void setCarsSpawnCount();

private:
    int m_carsSpawnCount;
    int m_carsSpeed;
    int m_carsLength;
    QList<LaneCarConfig> m_lanes;
    QList<Car*> m_cars; // todo: chang em_lanes and m_cars to std::list



};

#endif // CARMANAGER_H
