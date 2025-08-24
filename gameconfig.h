#ifndef GAMECONFIG_H
#define GAMECONFIG_H


struct ObstacleSize {
    int width;
    int height;
};

class GameConfig
{
public:
    GameConfig();
    enum class Direction{
        LEFT, UP, RIGHT, DOWN, STILL
    };

    enum class frogState{ // TODO: maybe delete?
        GRASS, ROAD
    };

    enum class obstacleType{
        BARRIER, CONE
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

    static const int CAR_WIDTH = 100;
    static const int CAR_HEIGHT= 50;
    static const int SPACE_BETWEEN_CARS = 70;

    static const int OBSTACLE_WIDTH = 45;
    static const int OBSTACLE_HEIGHT = 45;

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


};

#endif // GAMECONFIG_H
