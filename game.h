#ifndef GAME_H
#define GAME_H
#include "gamemodel.h"
#include "gameview.h"
#include "carmanager.h"
#include "frog.h"
#include "obstaclemanager.h"
#include "boostermanager.h"


class Game
{
public:
    Game(GameModel *model, GameView *view)
        : m_model(model), m_view(view){}
    //Game();
    void registerModel(GameModel *model);
    void registerView(GameView *view);

    void start();

    void callUpdate(float deltaTime);
    void callRender();
    void receiveControllerFrogInput(GameConfig::Direction direction);

private:
    GameModel *m_model;
    GameView *m_view;


    Frog *m_frog;
    CarManager *m_carManager;
    ObstacleManager *m_obstacleManager;
    BoosterManager *m_boosterManager;

    // std::string carsManager; // class to spawn and manage cars
    // std::string obstacleManager; // class to spawn and manage obstacles
    // std::string boosterManager; // class to spawn and manage boosters

};

#endif // GAME_H
