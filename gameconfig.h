#ifndef GAMECONFIG_H
#define GAMECONFIG_H


struct ObstacleSize {
    int width;
    int height;
};

struct BoosterSize {
    int width;
    int height;
};

/**
 * @brief Class responsible for holding constant data and enums for the game.
 */
class GameConfig
{
public:
    GameConfig();
    enum class Direction{
        LEFT, UP, RIGHT, DOWN, STILL
    };

    enum class frogState{
        GRASS, ROAD
    };

    enum class obstacleType{
        BARRIER, CONE
    };

    enum class boosterType{
        LIGHTNING, HEART, SLOW
    };

    static const int GAME_SCREEN_HEIGHT = 800;
    static const int GAME_SCREEN_WIDTH = 1200;

    static const int GAME_UNITS_HEIGHT = 800;
    static const int GAME_UNITS_WIDTH = 1200;

    static const int FROG_HEIGHT = 40;
    static const int FROG_WIDTH = 40;
    static const int FROG_LIVES = 3;
    static const int FROG_SPEED = 200;
    static const int FROG_STARTING_X = GAME_UNITS_WIDTH/2 - FROG_WIDTH;
    static const int FROG_STARTING_Y = GAME_UNITS_HEIGHT - FROG_HEIGHT;
    static const int FROG_BOOST_SPEED = 400;

    static const int LEVELS_TO_INCREASE_DIFFICULTY = 2;

    static const int CAR_WIDTH = 100;
    static const int CAR_HEIGHT= 50;
    static const int SPACE_BETWEEN_CARS = 70;
    static const int CAR_SLOWDOWN_SPEED = 100;
    static const int CAR_LEVEL_INCREASE_SPEED = 25;

    static const int OBSTACLE_WIDTH = 45;
    static const int OBSTACLE_HEIGHT = 45;

    static const int BOOSTER_WIDTH = 35;
    static const int BOOSTER_HEIGHT = 35;

    static const int BOOSTER_HIDE_X = GAME_UNITS_WIDTH + 100;
    static const int BOOSTER_HIDE_Y = GAME_UNITS_HEIGHT + 100;


    static ObstacleSize getObstacleSize(obstacleType type) {
        switch (type) {
        case obstacleType::BARRIER:
            return {45, 42};
        case obstacleType::CONE:
            return {30, 30};
        default:
            return {OBSTACLE_WIDTH, OBSTACLE_HEIGHT};
        }
    }

    static ObstacleSize getBoosterSize(boosterType type) {
        switch (type) {
        case boosterType::LIGHTNING:
            return {30, 30};
        case boosterType::HEART:
            return {30, 30};
        case boosterType::SLOW:
            return {30, 30};
        default:
            return {BOOSTER_WIDTH, BOOSTER_HEIGHT};
        }
    }


};

#endif // GAMECONFIG_H
