#ifndef GAMEUTILS_H
#define GAMEUTILS_H

#include <vector>
#include <QString>
#include "gameconfig.h"

class GameUtils
{
public:
    GameUtils();
    static std::vector<int> getRandomXCarCoordinate(int laneWidth, int carsInLane, int objectWidth);
    static int getRandomValue(int a, int b);
    static QString getRandomCarSpriteKey(bool goingLeft);
    static QString getObstacleSpriteKey(GameConfig::obstacleType);
    static GameConfig::obstacleType getRandomObstacleType();

};

#endif // GAMEUTILS_H
