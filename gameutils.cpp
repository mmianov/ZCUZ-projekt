#include "gameutils.h"
#include <random>
#include "gameconfig.h"



GameUtils::GameUtils() {}



/**
 * @brief Generates a list of random X coordinates.
 *
 * This method divides the lane width into segments based on the number of objects
 * (cars) and generates a random X coordinate within each segment. The generated
 * coordinates ensure that objects do not overlap and respect their width.
 *
 * @param laneWidth - width of the lane
 * @param carsInLane - number of cars in lane
 * @param objectWidth - width of the car object
 * @return int vector with points
 *
 */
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

/**
 * @brief Generates a list of random X coordinates for objects in a lane.
 *
 * This method generates a specified number of random X coordinates within the
 * given lane width, taking into account the width of each object to ensure they
 * fit within the lane boundaries. Unlike segmented spawning, the coordinates
 * can be anywhere within the lane.
 *
 * @param laneWidth The total width of the lane in pixels.
 * @param objectsCount The number of objects to generate coordinates for.
 * @param objectWidth The width of each object in pixels.
 * @return std::vector<int> A vector containing random X coordinates for each object.
 *
 * @note The generated coordinates may overlap since there is no segmentation.
 */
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


/**
 * @brief Gets a random car sprite. The purpose of this method is to make sure there is a variety of car colors in the game.
 * @param goingLeft - true if the car is going left, false otherwise
 * @return QString with the sprite key
 */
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


/**
 * @brief Maps obstacleType to its sprite key.
 * @param type - obstacleType as defined in GameConfig
 * @return QString with the sprite key
 */
QString GameUtils::getObstacleSpriteKey(GameConfig::obstacleType type) {
    switch (type) {
    case GameConfig::obstacleType::BARRIER:
        return "obstacle_barrier";
    case GameConfig::obstacleType::CONE:
        return "obstacle_cone";
    default: return "obstacle_barrier";
    }

}

/**
 * @brief Maps boosterType to its sprite key.
 * @param type - boosterType as defined in GameConfig
 * @return QString with the sprite key
 */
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


/**
 * @brief Gets random obstacle type. The purpose of this method is to make sure there is a variety of obstacle types in the game.
 * @return obstacleType as defined in GameConfig
 */
GameConfig::obstacleType GameUtils::getRandomObstacleType() {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    constexpr int N = 2;
    std::uniform_int_distribution<> distrib(0, N - 1);

    int choice = distrib(gen);
    return static_cast<GameConfig::obstacleType>(choice);
}


/**
 * @brief Gets random booster type. The purpose of this method is to make sure there is a variety of booster types in the game
 * @return boosterType as defined in GameConfig
 */
GameConfig::boosterType GameUtils::getRandomBoosterType() {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    constexpr int N = 3;
    std::uniform_int_distribution<> distrib(0, N - 1);

    int choice = distrib(gen);
    return static_cast<GameConfig::boosterType>(choice);
}



/**
 * @brief Generates a random value
 * @param a - random value from
 * @param b - random value to
 * @return random integer value within the scope
 */
int GameUtils::getRandomValue(int a, int b){
    // static to not reseed every function call
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(a, b);
    return distrib(gen);
}

