#ifndef GAMECONFIG_H
#define GAMECONFIG_H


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

    enum class obstacleType{  // TODO: maybe delete?
        TREE, BIN
    };

    static const int GAME_SCREEN_HEIGHT = 800; // 400
    static const int GAME_SCREEN_WIDTH = 1200; // 600

    static const int GAME_UNITS_HEIGHT = 800; //400
    static const int GAME_UNITS_WIDTH = 1200; //600


    static const int FROG_HEIGHT = 40;
    static const int FROG_WIDTH = 40;
    static const int FROG_LIVES = 3;
    static const int FROG_SPEED = 400;
    static const int FROG_STARTING_X = GAME_UNITS_WIDTH/2 - FROG_WIDTH;
    static const int FROG_STARTING_Y = GAME_UNITS_HEIGHT - FROG_HEIGHT;

    static const int CAR_WIDTH = 100;
    static const int CAR_HEIGHT= 50;
    static const int CAR_SPEED = 100;


    // todo: change
    static const int CAR_SPAWN_LEFT_X = -50;
    static const int CAR_SPAWN_RIGHT_X = 200;

    static const int CAR_SPAWN_LANE1_Y = 100;
    static const int CAR_SPAWN_LANE2_Y = 200;
    static const int CAR_SPAWN_LANE3_Y = 300;
};

#endif // GAMECONFIG_H
