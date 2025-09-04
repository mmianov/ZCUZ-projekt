#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
#include <QGraphicsRectItem>
#include <QPointF>
#include "gameobjectobserver.h"


/**
 * @brief Abstract class responsible for creating a generic game object. It contains generic calls to get X and Y location as well as width and height
 * of the object. Each game object has its own Observer to draw it on QT scene, in accordance with Observer programming pattern.
 *
 * @note Currently, both move() and prepareMove() are abstract. However, their implementation in Frog, Obstacle, Car or Booster is pretty much the same.
 * The reason for such a decision comes from the need of flexibility - although now the classes that inherit from GameObject behave the same, it might change
 * in the future. Abstract class approach gives more control over any changes in the future.
 */
class GameObject
{
public:
    GameObject(int x, int y, int width, int height)
        : m_x(x), m_y(y), m_width(width), m_height(height) {}
    GameObject(){}

    virtual void move(QPointF coordinates)=0;
    virtual QPointF prepareMove(float deltaTime)=0;

    int getX() const { return m_x; }
    int getY() const { return m_y; }
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }
    GameObjectObserver *getObserver();

    void attachObserver(GameObjectObserver *observer);
    void detachObserver(GameObjectObserver *observer);
    void notify();


protected:
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    GameObjectObserver *m_observer;

};

#endif // GAMEOBJECT_H


