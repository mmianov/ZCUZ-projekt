#include "obstaclemanager.h"
#include "gameutils.h"
#include "gameconfig.h"
#include "obstacle.h"
#include "gameobjectobserver.h"

ObstacleManager::ObstacleManager() {}

/**
 * @brief Spawns Obstacle object according to defined max and min values.
 *
 * Obstacles are spawned at random X coordinates and can overlap, Y spawn coodinates are defined in configuration file.
 * Each Obstacle is given a random type.
 */
void ObstacleManager::spawnObjects(){
    foreach (int spawnPointYCoordinate, m_obsacleSpawnYCoordinates) {
        int obstacleNum = GameUtils::getRandomValue(m_obstaclesMinSpawnCount, m_obstaclesMaxSpawnCount);

        std::vector<int> xSpawnPoints = GameUtils::getRandomXCarCoordinate(GameConfig::GAME_UNITS_WIDTH, obstacleNum, GameConfig::OBSTACLE_WIDTH);

        foreach (int xSpawnPoint, xSpawnPoints) {

            GameConfig::obstacleType obstacleType =  GameUtils::getRandomObstacleType();
            auto size = GameConfig::getObstacleSize(obstacleType);
            int offset = (obstacleType == GameConfig::obstacleType::CONE) ? 10 : 0;

            Obstacle *obstacle = new Obstacle(xSpawnPoint, spawnPointYCoordinate + offset,
                                             size.width, size.height,
                                             obstacleType);
            m_obstacles.append(obstacle);
        }
    }
    qDebug() << "[*] obstacleManager.spawnObjects() finished";
}

/**
 * @brief Updates the position of each Obstacle object
 * @param deltaTime - time elapsed since last update
 *
 * @note Currently not in use, implemented because ObstacleManager inherits from abstract class.
 */
void ObstacleManager::updateObjects(float deltaTime){
    qDebug() << "update";
}


/**
 * @brief Initializes observers for Obstacle objects.
 */
void ObstacleManager::initObservers(){
    foreach (Obstacle *obstacle, m_obstacles) {
        GameObjectObserver *obstacleObserver = new GameObjectObserver(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());
        QString spriteKey = GameUtils::getObstacleSpriteKey(obstacle->getType());
        obstacleObserver->setSprite(spriteMapper[spriteKey]);
        obstacle->attachObserver(obstacleObserver);
    }

}

/**
 * @brief Gets observers from all the Obstacles in m_obstacles.
 * @return vector of pointers to GameObjectObserver
 */
std::list<GameObjectObserver*> ObstacleManager::getObstacleObservers(){
    std::list<GameObjectObserver*> obstacleObservers;
    foreach (Obstacle *obstacle, m_obstacles) {
        obstacleObservers.push_back(obstacle->getObserver());
    }
    return obstacleObservers;
}


/**
 * @brief Spawns a new obstacle at the specified Y coordinate.
 *
 * @param ySpawnPoint - Y coordinate at which to spawn the obstacle.
 * @return pointer to the newly created Obstacle.
 */
Obstacle* ObstacleManager::spawnAdditionalObstacle(int ySpawnPoint){

    int xSpawnPoint = GameUtils::getRandomXCarCoordinate(GameConfig::GAME_UNITS_WIDTH, 1, GameConfig::OBSTACLE_WIDTH).front();
    GameConfig::obstacleType obstacleType =  GameUtils::getRandomObstacleType();
    auto size = GameConfig::getObstacleSize(obstacleType);
    int offset = (obstacleType == GameConfig::obstacleType::CONE) ? 10 : 0;

    Obstacle *obstacle = new Obstacle(xSpawnPoint, ySpawnPoint + offset,
                                      size.width, size.height,
                                      obstacleType);
    m_obstacles.append(obstacle);
    return obstacle;

    qDebug() << "[*] obstacleManager.spawnAdditionalObstacle() finished (" << obstacle->getX() << ", " << obstacle->getY() << ")";
}


GameObjectObserver* ObstacleManager::initSingleObserver(Obstacle *obstacle){
    GameObjectObserver *obstacleObserver = new GameObjectObserver(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());
    QString spriteKey = GameUtils::getObstacleSpriteKey(obstacle->getType());
    obstacleObserver->setSprite(spriteMapper[spriteKey]);
    obstacle->attachObserver(obstacleObserver);

    return obstacleObserver;
}

