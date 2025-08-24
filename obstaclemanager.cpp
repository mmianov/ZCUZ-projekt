#include "obstaclemanager.h"
#include "gameutils.h"
#include "gameconfig.h"
#include "obstacle.h"
#include "gameobjectobserver.h"

ObstacleManager::ObstacleManager() {}

void ObstacleManager::spawnObjects(){
    foreach (int spawnPointYCoordinate, m_obsacleSpawnYCoordinates) {
        int obstacleNum = GameUtils::getRandomValue(m_obstaclesMinSpawnCount, m_obstaclesMaxSpawnCount);

        std::vector<int> xSpawnPoints = GameUtils::getRandomXCarCoordinate(GameConfig::GAME_UNITS_WIDTH, obstacleNum, GameConfig::CAR_WIDTH);

        foreach (int xSpawnPoint, xSpawnPoints) {

            GameConfig::obstacleType obstacleType =  GameUtils::getRandomObstacleType();
            auto size = GameConfig::getObstacleSize(obstacleType);
            int offset = (obstacleType == GameConfig::obstacleType::CONE) ? 10 : 0;

            Obstacle *obstacle = new Obstacle(xSpawnPoint, spawnPointYCoordinate + offset,
                                             size.width, size.height,
                                             obstacleType);
            m_obstacles.append(obstacle);
        }

    qDebug() << "[*] obstacleManager.spawnObjects() finished";
    }
}


void ObstacleManager::updateObjects(float deltaTime){
    qDebug() << "update";
}


void ObstacleManager::initObservers(){
    qDebug() << "init";

    foreach (Obstacle *obstacle, m_obstacles) {
        GameObjectObserver *obstacleObserver = new GameObjectObserver(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());
        QString spriteKey = GameUtils::getObstacleSpriteKey(obstacle->getType());
        obstacleObserver->setSprite(spriteMapper[spriteKey]);
        obstacle->attachObserver(obstacleObserver);
    }

}


std::list<GameObjectObserver*> ObstacleManager::getObstacleObservers(){
    std::list<GameObjectObserver*> obstacleObservers;
    foreach (Obstacle *obstacle, m_obstacles) {
        obstacleObservers.push_back(obstacle->getObserver());
    }
    return obstacleObservers;
}

