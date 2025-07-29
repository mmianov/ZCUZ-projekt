#ifndef GAME_H
#define GAME_H
#include "gamemodel.h"
#include "gameview.h"
#include "gamecontroller.h"
#include <string>

class Game
{
public:
    Game(GameModel *model, GameView *view, GameController *controller)
        : m_model(model), m_view(view), m_controller(controller){}
    void start();

private:
    GameModel *m_model;
    GameView *m_view;
    GameController *m_controller;
    std::string carsManager; // class to spawn and manage cars
    std::string obstacleManager; // class to spawn and manage obstacles
    std::string boosterManager; // class to spawn and manage boosters




};

#endif // GAME_H
