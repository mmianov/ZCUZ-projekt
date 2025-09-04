#ifndef GAMEUTILS_H
#define GAMEUTILS_H

#include <vector>
#include <QString>
#include "gameconfig.h"

/**
 * @brief Class responsible for handling various tasks like generating random values and mapping sprite keys.
 */
class GameUtils
{
public:
    GameUtils();
    static std::vector<int> getRandomXCarCoordinate(int laneWidth, int carsInLane, int objectWidth);
    static std::vector<int> getRandomXCoordinates(int laneWidth, int objectsCount, int objectWidth);
    static int getRandomValue(int a, int b);
    static QString getRandomCarSpriteKey(bool goingLeft);
    static QString getObstacleSpriteKey(GameConfig::obstacleType);
    static QString getBoosterSpriteKey(GameConfig::boosterType type);
    static GameConfig::obstacleType getRandomObstacleType();
    static GameConfig::boosterType getRandomBoosterType();

};

#endif // GAMEUTILS_H
