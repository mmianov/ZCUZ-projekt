#ifndef GAMEOBJECTMANAGER_H
#define GAMEOBJECTMANAGER_H

#include "gameobject.h"
#include <_mingw_mac.h>

class GameObjectManager
{
public:
    GameObjectManager();
    virtual ~GameObjectManager();

    virtual void spawnObjects() = 0;
    virtual void updateObjects(float deltaTime) = 0;
    //virtual void destroyObjects() =0; // TODO: implement
    virtual void readMapLayout() = 0;
    virtual void initObservers() = 0;

    int getObjectsCount() const { return m_gameObjects.size(); }
    const QList<GameObject*>& getObjects() const { return m_gameObjects; } // TODO: if not used, delete it

protected:
    QList<GameObject*> m_gameObjects; // TODO: get rid of ?
};

#endif // GAMEOBJECTMANAGER_H


// Manger ma za zadanie
/*
- przechowywać obiekty którymi zarządza (samochody, przeszkody itp)
- spawnować te obiekty
- mieć możliwość updatowania obiektów
- niszczyć je jeśli jest taka potrzeba
- zwrócić informacje o przechowywanych obiektach

*/
