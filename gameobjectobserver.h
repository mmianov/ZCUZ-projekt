#ifndef GAMEOBJECTOBSERVER_H
#define GAMEOBJECTOBSERVER_H
#include <QGraphicsRectItem>
#include <QColor>
#include <QPixmap>
#include <qbrush.h>


struct SpriteInfo {
    QString spriteSheetPath;
    int xIndex;
    int yIndex;
    int spriteWidth;
    int spriteHeight;
};

extern QMap<QString, SpriteInfo> spriteMapper;


class GameObjectObserver : public QGraphicsPixmapItem
{
public:
    GameObjectObserver(int x, int y, int width, int heigth)
        :m_x(x), m_y(y), m_width(width), m_height(heigth){
        // QPixmap pix(":/assets/city_cars_2.png");
        // pix = pix.scaled(m_width, m_height, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        // setPixmap(pix);
        setPos(x, y);
        //setRect(0, 0,  m_width, m_height);
    }
    void setColor(QColor color);
    void setSprite(const SpriteInfo &info);
    void update(int x, int y);
    void draw();

private:
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    QColor m_color;


};

#endif // GAMEOBJECTOBSERVER_H

/*
LEGACY


class GameObjectObserver : public QGraphicsRectItem
{
public:
    GameObjectObserver(int x, int y, int width, int heigth)
        :m_x(x), m_y(y), m_width(width), m_height(heigth){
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


};
*/
