#ifndef GAMEOBJECTMANAGER_H
#define GAMEOBJECTMANAGER_H

#include "gameobject.h"
#include <_mingw_mac.h>

/**
 * @brief Abstract class responsible for managing GameObjects.
 *
 * This class is an abstract class. Each manager has the responsibility of spawning and updating their Objects as well as initating their observers.
 * However, the way it is done may very depending on the class that inherited from GameObject, which is why abstract class and the ability to override methods
 * comes very handy.
 *
 * @note Although m_gameObjects is not currently used because each child class has its own list with defined object type (for example Car), it stays within
 * the class should there be a need to use it later on.
 *
 */
class GameObjectManager
{
public:
    GameObjectManager();
    virtual ~GameObjectManager();

    virtual void spawnObjects() = 0;
    virtual void updateObjects(float deltaTime) = 0;
    virtual void initObservers() = 0;

protected:
    QList<GameObject*> m_gameObjects;
};

#endif // GAMEOBJECTMANAGER_H
