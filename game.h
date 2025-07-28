#ifndef GAME_H
#define GAME_H

#include <string>

class Game
{
public:
    Game();
    void start(); // initializes things, called from main?

private:
    std::string carsManager; // class to spawn and manage cars
    std::string obstacleManager; // class to spawn and manage obstacles
    std::string boosterManager; // class to spawn and manage boosters




};

#endif // GAME_H
