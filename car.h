#ifndef CAR_H
#define CAR_H
#include <QGraphicsRectItem>
#include "gameconfig.h"
#include "gameobject.h"

/**
 * @brief Class responsible for representing Car objects in the game.
 */
class Car : public GameObject
    {
    public:
        Car(int x, int y, int width, int height, int speed,  GameConfig::Direction direction)
            : GameObject(x, y, width, height), m_speed(speed), m_direction(direction), m_tempSpeed(speed) {}

        QPointF prepareMove(float deltaTime) override;
        void move(QPointF coordinates) override;

        const int getSpeed() {return m_speed;}
        const int getTempSpeed(){return m_tempSpeed;}
        void setSpeed(int speed){m_speed = speed;}
        void setTempSpeed(int speed){m_tempSpeed = speed;}
        const GameConfig::Direction getDirection() {return m_direction;}

    private:
        int m_speed;
        int m_tempSpeed;
        GameConfig::Direction m_direction;

    };


#endif // CAR_H
