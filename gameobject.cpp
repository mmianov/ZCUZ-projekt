#include "gameobject.h"


/**
 * @brief Attaches observer to the GameObject.
 * @param observer - pointer to GameObjectObserver object
 */
void GameObject::attachObserver(GameObjectObserver* observer){
    m_observer = observer;

}


/**
 * @brief Detaches observer from the GameObject.
 * @param observer - pointer to GameObjectObserver object
 */
void GameObject::detachObserver(GameObjectObserver* observer){
    if (m_observer == observer) {
        m_observer = nullptr;
    }
}

/**
 * @brief Notifies the observer in the form of update() call.
 */
void GameObject::notify(){
    m_observer->update(m_x, m_y);
}


/**
 * @brief Gets pointer GameObjectObserver object.
 * @return pointer to GameObjectObserver object
 */
GameObjectObserver* GameObject::getObserver(){
    return m_observer;
}
