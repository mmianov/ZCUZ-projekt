#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include <QRectF>
#include <QVector>
#include "frog.h"

class GameModel {
public:
    GameModel();
    ~GameModel();

    void update(float deltaTime);
    Frog *getFrog();
    void setFrogDirection(GameConfig::Direction direction);

    void spawnCars(int n);
    void spawnObstacles(int n);

    void updateFrog(float deltaTime);
    void updateCars(float deltaTime);
private:
    Frog *m_frog;

    //void spawnCars(int n);
    // void spawnObstacles(int n);

    // void updateFrog(float deltaTime);
    // void updateCars(float deltaTime);

    bool checkRectCollision(int xA, int yA, int widthA, int heightA,
                            int xB, int yB, int widthB, int heightB);

    bool checkObstacleCollision(QPointF temp_coordinates);
    bool checkCarCollision(QPointF temp_coordinates);
    QPointF checkAndSetCarPosition(QPointF temp_coordinates);
};

#endif // GAME_MODEL_H
