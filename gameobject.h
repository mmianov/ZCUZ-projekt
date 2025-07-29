#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
#include <QGraphicsRectItem>
#include <QPointF>

// TODO

/*
GameObject musi mieć by deafult jako Subject, czyli mieć opcje
    void attachObserver(GameObjectObserver *observer);
    void detachObserver(GameObjectObserver *observer);
    void notify();


*/

class GameObject : public QGraphicsRectItem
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

protected:
    int m_x;
    int m_y;
    int m_width;
    int m_height;

};

#endif // GAMEOBJECT_H


