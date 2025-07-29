#ifndef GAMEOBJECTOBSERVER_H
#define GAMEOBJECTOBSERVER_H
#include <QGraphicsRectItem>
#include <QColor>
#include <qbrush.h>
#include "gameobject.h"

// GameObjectDrawer
class GameObjectObserver : public QGraphicsRectItem
{
public:
    GameObjectObserver(int width, int heigth)
        :m_width(width), m_height(heigth){
        setRect(0, 0,  m_width, m_height);
    }
    void setColor(QColor color);
    void update(int x, int y);
    void draw();

private:
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    QColor m_color;

   /* std::list<GameObject *> l_subjects;*/ // tutaj będą trzymane pass by reference wszystkie obiekty i po prostu będzie leciały update po kolei,
    // i wtedy każdy z nich będzie odpytany o x,y i tyle

    // void attachSubject(GameObject *object);
    // void detachSubject(GameObject *object);

};

#endif // GAMEOBJECTOBSERVER_H

