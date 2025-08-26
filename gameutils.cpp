#include "gameutils.h"
#include <random>
#include "gameconfig.h"



GameUtils::GameUtils() {}



// change name to not include car
std::vector<int> GameUtils::getRandomXCarCoordinate(int laneWidth, int carsInLane, int objectWidth) {
    std::vector<int> spawnPoints;

    int segmentWidth = laneWidth / carsInLane;

    std::random_device rd;
    std::mt19937 gen(rd());

    for (int i = 0; i < carsInLane; i++) {
        int xStart = i * segmentWidth;
        int xEnd = (i + 1) * segmentWidth - objectWidth;
        // if object too wide
        if (xEnd < xStart) xEnd = xStart;

        std::uniform_int_distribution<> distrib(xStart, xEnd);
        int carX = distrib(gen);

        spawnPoints.push_back(carX);
    }

    return spawnPoints;
}


std::vector<int> GameUtils::getRandomXCoordinates(int laneWidth, int objectsCount, int objectWidth) {
    std::vector<int> spawnPoints;

    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<> distrib(0, laneWidth - objectWidth);

    for (int i = 0; i < objectsCount; i++) {
        int x = distrib(gen);
        spawnPoints.push_back(x);
    }

    return spawnPoints;
}


QString GameUtils::getRandomCarSpriteKey(bool goingLeft) {
    static const std::vector<QString> colors = {
        "car_pink",
        "car_blue",
        "car_dark_blue",
        "car_green"
    };

    // static to not reseed every function call
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, static_cast<int>(colors.size()) - 1);

    QString color = colors[distrib(gen)];
    return goingLeft ? color + "_left" : color + "_right";
}


QString GameUtils::getObstacleSpriteKey(GameConfig::obstacleType type) {
    switch (type) {
    case GameConfig::obstacleType::BARRIER:
        return "obstacle_barrier";
    case GameConfig::obstacleType::CONE:
        return "obstacle_cone";
    default: return "obstacle_barrier";
    }

}


QString GameUtils::getBoosterSpriteKey(GameConfig::boosterType type) {
    switch (type) {
    case GameConfig::boosterType::LIGHTNING:
        return "booster_lightning";
    case GameConfig::boosterType::HEART:
        return "booster_heart";
    case GameConfig::boosterType::SLOW:
        return "booster_slow";
    default: return "booster_heart";
    }

}





GameConfig::obstacleType GameUtils::getRandomObstacleType() {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    constexpr int N = 2;
    std::uniform_int_distribution<> distrib(0, N - 1);

    int choice = distrib(gen);
    return static_cast<GameConfig::obstacleType>(choice);
}


GameConfig::boosterType GameUtils::getRandomBoosterType() {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    constexpr int N = 3;
    std::uniform_int_distribution<> distrib(0, N - 1);

    int choice = distrib(gen);
    return static_cast<GameConfig::boosterType>(choice);
}




int GameUtils::getRandomValue(int a, int b){
    // static to not reseed every function call
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(a, b);
    return distrib(gen);
}

