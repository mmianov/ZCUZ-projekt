#include "gameobject.h"

// GameObject::GameObject() {}


void GameObject::attachObserver(GameObjectObserver* observer){
    //list_observer.push_back(observer);
    m_observer = observer;

}

void GameObject::detachObserver(GameObjectObserver* observer){
    // list_observer.remove(observer);
    if (m_observer == observer) {
        m_observer = nullptr;
    }
}

void GameObject::notify(){
    m_observer->update(m_x, m_y);
}


GameObjectObserver* GameObject::getObserver(){
    return m_observer;
}
