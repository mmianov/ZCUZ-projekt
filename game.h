#ifndef GAME_H
#define GAME_H
#include "gamemodel.h"
#include "gameview.h"
#include "carmanager.h"
#include "frog.h"
#include "obstaclemanager.h"
#include "boostermanager.h"
#include "gamemap.h"

/**
 * @brief Class responsible for initiating the game and calling different program components within the MVC pattern to execute the game.
 */
class Game
{

public:
    Game(GameModel *model, GameView *view);

    void start();
    void handleGameOver();
    void restartGame();

    void callUpdate(float deltaTime);
    void callRender();
    void receiveControllerFrogInput(GameConfig::Direction direction);

private:
    int m_level = 1;
    bool m_isGameOver = false;
    GameModel *m_model;
    GameView *m_view;

    GameMap *m_map;
    Frog *m_frog;
    CarManager *m_carManager;
    ObstacleManager *m_obstacleManager;
    BoosterManager *m_boosterManager;

    bool checkLevelFinished();
    void reloadMap();

};

#endif // GAME_H
