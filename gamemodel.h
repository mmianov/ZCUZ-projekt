#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include <QRectF>
#include <QVector>
#include "frog.h"
#include "carmanager.h"
#include "obstaclemanager.h"
#include "boostermanager.h"

class GameModel {
public:
    GameModel();
    ~GameModel();

    void update(float deltaTime);
    Frog *getFrog();
    void setFrogDirection(GameConfig::Direction direction);

    void spawnCars(int n);
    void spawnObstacles(int n);

    static void updateFrog(Frog *frog, float deltaTime);
    static void updateCars(float deltaTime);

    // UPDATE: methods are now public and  static to function as utils
    // (maybe later pack them into Utils class?)
    static bool checkRectCollision(int xA, int yA, int widthA, int heightA,
                                   int xB, int yB, int widthB, int heightB);
    //static bool checkObstacleCollision(Frog *frog, QPointF temp_coordinates);
    static bool checkFrogCarCollision(QPointF tempFrogCoordinates, CarManager *carManager);
    static bool checkFrogObstacleCollision(QPointF tempFrogCoordinates, ObstacleManager* obstacleManager);
    static void checkFrogBoosterCollision(QPointF tempFrogCoordinates, BoosterManager* boosterManager);
    static QPointF checkAndSetCarPosition(QPointF temp_coordinates); //todo: change to camelCase


private:
    Frog *m_frog;

    //void spawnCars(int n);
    // void spawnObstacles(int n);

    // void updateFrog(float deltaTime);
    // void updateCars(float deltaTime);



};

#endif // GAME_MODEL_H
