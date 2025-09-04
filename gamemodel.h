#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include <QRectF>
#include <QVector>
#include "frog.h"
#include "carmanager.h"
#include "obstaclemanager.h"
#include "boostermanager.h"

/**
 * @brief Class responsible for game logic and mechanics. It has static methods that are meant to update the state of the game.
 */
class GameModel {
public:
    GameModel();
    ~GameModel();

    static bool checkRectCollision(int xA, int yA, int widthA, int heightA,
                                   int xB, int yB, int widthB, int heightB);
    static bool checkFrogCarCollision(QPointF tempFrogCoordinates, CarManager *carManager);
    static bool checkFrogObstacleCollision(QPointF tempFrogCoordinates, ObstacleManager* obstacleManager);
    static void checkFrogBoosterCollision(QPointF tempFrogCoordinates, BoosterManager* boosterManager);
    static QPointF checkAndSetCarPosition(QPointF temp_coordinates);


private:
    Frog *m_frog;
};

#endif // GAME_MODEL_H
