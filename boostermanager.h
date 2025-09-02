#ifndef BOOSTERMANAGER_H
#define BOOSTERMANAGER_H

#include "gameobjectmanager.h"
#include "booster.h"
#include "gameconfig.h"


struct boosterEvent {
    GameConfig::boosterType type;
    bool isCurrentlyActive;
};



class BoosterManager : public GameObjectManager
{
public:
    BoosterManager();

    void spawnObjects() override;
    void updateObjects(float deltaTime) override;
    void initObservers() override;

    QList<Booster*> getBoosters() {return m_boosters;}
    std::list<GameObjectObserver*> getBoosterObservers();
    void setActiveBoosters();
    std::list<GameConfig::boosterType> getActiveBoosterTypes(){return m_activeBoosterTypes;}
    void clearActiveBoosterTypes(){m_activeBoosterTypes.clear();}
    void removeActiveBooster(GameConfig::boosterType type);

    void setBoosterSpawnCountRange(int boosterMinSpawnCount, int boosterMaxSpawnCount) {
        m_boostersMinSpawnCount = boosterMinSpawnCount;
        m_boostersMaxSpawnCount = boosterMaxSpawnCount;
    }

    void setYCoordinateBoosterSpawnPoints(std::vector<int> spawnPoints) {m_boostersSpawnYCoordinates = spawnPoints;}
    std::vector<int> getYCoordinateBoosterSpawnPoints(){return m_boostersSpawnYCoordinates;}
    void changeBoosters();



private:
    std::vector<int> m_boostersSpawnYCoordinates;
    int m_boostersMinSpawnCount;
    int m_boostersMaxSpawnCount;
    QList<Booster*> m_boosters;
    std::list<GameConfig::boosterType> m_activeBoosterTypes;

    bool checkIfBoosterActive(GameConfig::boosterType);
};

#endif // BOOSTERMANAGER_H

/*
class ObstacleManager : public GameObjectManager
{
public:
    ObstacleManager();

    void spawnObjects() override;
    void updateObjects(float deltaTime) override;
    void initObservers() override;

    QList<Obstacle*> getObstacles() {return m_obstacles;}
    std::list<GameObjectObserver*> getObstacleObservers();

    void setObstacleSpawnCountRange(int obstaclesMinSpawnCount, int obstaclesMaxSpawnCount) {
        m_obstaclesMinSpawnCount = obstaclesMinSpawnCount;
        m_obstaclesMaxSpawnCount = obstaclesMaxSpawnCount;
    }

    void setYCoordinateObstacleSpawnPoints(std::vector<int> spawnPoints) {m_obsacleSpawnYCoordinates = spawnPoints;}

private:
    std::vector<int> m_obsacleSpawnYCoordinates;
    int m_obstaclesMinSpawnCount;
    int m_obstaclesMaxSpawnCount;
    QList<Obstacle*> m_obstacles;
};
*/
