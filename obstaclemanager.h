#ifndef OBSTACLEMANAGER_H
#define OBSTACLEMANAGER_H
#include "gameobjectmanager.h"
#include "obstacle.h"

/**
 * @brief Class responsible for managing Obstacle objects, including spawning obstacles and updating their values.
 */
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
    std::vector<int> getYCoordinateObstacleSpawnPoints(){return m_obsacleSpawnYCoordinates;}

    Obstacle* spawnAdditionalObstacle(int ySpawnPoint);
    GameObjectObserver* initSingleObserver(Obstacle* obstacle);

private:
    std::vector<int> m_obsacleSpawnYCoordinates;
    int m_obstaclesMinSpawnCount;
    int m_obstaclesMaxSpawnCount;
    QList<Obstacle*> m_obstacles;
};

#endif // OBSTACLEMANAGER_H
