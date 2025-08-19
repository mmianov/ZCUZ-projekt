#include "gameview.h"
#include "car.h"
#include "frog.h"
#include "obstacle.h"
#include <Qt>
#include <qbrush.h>
#include <QRectF>

GameView::GameView(QWidget *parent) // parent widget could be deleted?
    : QGraphicsView(parent) {

    // Set scene and view dimensions to match
    setScene(&m_scene);
    m_scene.setSceneRect(0, 0, GameConfig::GAME_UNITS_WIDTH, GameConfig::GAME_UNITS_HEIGHT);
    setFixedSize(GameConfig::GAME_SCREEN_WIDTH, GameConfig::GAME_SCREEN_HEIGHT);

    //Disable scrolling
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // Not sure if thats needed, I dont understand it at this point (todo: QT docs read)
    //setTransform(QTransform());  // No scaling (1:1 ratio)
    //setRenderHint(QPainter::Antialiasing, true); // Smooth rendering

    // // Add Frog object to thse scene
    // Frog* frog = m_model->getFrog();
    // m_scene.addItem(frog);
    // frog->setRect(0, 0, frog->getWidth(), frog->getHeight());
    // frog->setBrush(Qt::green);

    // // Add Car objects to the scene
    // foreach (Car* car, Car::s_carsManager) {
    //     m_scene.addItem(car);
    //     car->setRect(0, 0, car->getWidth(), car->getHeight());
    //     car->setBrush(Qt::red);
    // }

    // // Add Obstacle objects to the scene
    // foreach (Obstacle* obstacle, Obstacle::s_obstacleManager) {
    //     m_scene.addItem(obstacle);

    //     obstacle->setRect(0, 0, obstacle->getWidth(), obstacle->getHeight());
    //     obstacle->setBrush(Qt::yellow);
    //     obstacle->setPos(obstacle->getX(), obstacle->getY());

    //     qDebug() << "Logical: (" << obstacle->getX() << ", " << obstacle->getY() << ") "
    //              << "ScenePos: (" << obstacle->scenePos().x() << ", " << obstacle->scenePos().y() << ")";

    // }


}

void GameView::render() {
    //drawFrog();
    //drawCars();

}

// // change Frog QGraphicsRectItem position on screen
// void GameView::drawFrog(){
//     Frog* frog = m_model->getFrog();
//     frog->setPos(frog->getX(), frog->getY());
// }

// // change Car QGraphicsRectItem position on screen
// void GameView::drawCars(){
//     foreach (Car* car, Car::s_carsManager) {
//         car->setPos(car->getX(), car->getY());
//     }
// }

// // For now, this function is not needed, as once we set the obstacle we dont want them to move
// // It could be used in the future to move them within levels maybe?
// void GameView::drawObstacles(){
//     foreach (Obstacle* obstacle, Obstacle::s_obstacleManager) {
//         obstacle->setPos(obstacle->getX(), obstacle->getY());
//     }
// }


void GameView::addFrogToScene(GameObjectObserver *frogObserver){
    m_scene.addItem(frogObserver);
    frogObserver->setColor(Qt::green);
}


void GameView::addCarsToScene(std::list<GameObjectObserver*> carObservers){
    foreach (GameObjectObserver *carObserver, carObservers) {
        m_scene.addItem(carObserver);
        carObserver->setColor(Qt::red);
    }
}


// TODO: change
void GameView::addRoadToScene(){
    QGraphicsRectItem* road = m_scene.addRect(0, 0, 800, 200, Qt::NoPen, QBrush(Qt::green));
    road->setZValue(-100); // make sure it's below everything else
}



// LEGACY

/*
GameView::GameView(GameModel *model, QWidget *parent) // parent widget could be deleted?
    : QGraphicsView(parent), m_model(model) {

    // Set scene and view dimensions to match
    setScene(&m_scene);
    m_scene.setSceneRect(0, 0, GameConfig::GAME_UNITS_WIDTH, GameConfig::GAME_UNITS_HEIGHT);
    setFixedSize(GameConfig::GAME_SCREEN_WIDTH, GameConfig::GAME_SCREEN_HEIGHT);

    //Disable scrolling
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // Not sure if thats needed, I dont understand it at this point (todo: QT docs read)
    //setTransform(QTransform());  // No scaling (1:1 ratio)
    //setRenderHint(QPainter::Antialiasing, true); // Smooth rendering

    // Add Frog object to thse scene
    Frog* frog = m_model->getFrog();
    m_scene.addItem(frog);
    frog->setRect(0, 0, frog->getWidth(), frog->getHeight());
    frog->setBrush(Qt::green);

    // Add Car objects to the scene
    foreach (Car* car, Car::s_carsManager) {
        m_scene.addItem(car);
        car->setRect(0, 0, car->getWidth(), car->getHeight());
        car->setBrush(Qt::red);
    }

    // Add Obstacle objects to the scene
    foreach (Obstacle* obstacle, Obstacle::s_obstacleManager) {
        m_scene.addItem(obstacle);

        obstacle->setRect(0, 0, obstacle->getWidth(), obstacle->getHeight());
        obstacle->setBrush(Qt::yellow);
        obstacle->setPos(obstacle->getX(), obstacle->getY());

        qDebug() << "Logical: (" << obstacle->getX() << ", " << obstacle->getY() << ") "
                 << "ScenePos: (" << obstacle->scenePos().x() << ", " << obstacle->scenePos().y() << ")";

    }


}

void GameView::render() {
    drawFrog();
    drawCars();

}

// change Frog QGraphicsRectItem position on screen
void GameView::drawFrog(){
    Frog* frog = m_model->getFrog();
    frog->setPos(frog->getX(), frog->getY());
}

// change Car QGraphicsRectItem position on screen
void GameView::drawCars(){
    foreach (Car* car, Car::s_carsManager) {
        car->setPos(car->getX(), car->getY());
    }
}

// For now, this function is not needed, as once we set the obstacle we dont want them to move
// It could be used in the future to move them within levels maybe?
void GameView::drawObstacles(){
    foreach (Obstacle* obstacle, Obstacle::s_obstacleManager) {
        obstacle->setPos(obstacle->getX(), obstacle->getY());
    }
}


void GameView::addObserver(GameObjectObserver *observer){
    l_observers.push_back(observer);
}


void GameView::removeObserver(GameObjectObserver *observer){
    l_observers.remove(observer);
}

void GameView::callObservers(){
    for (GameObjectObserver *observer : l_observers) {
        observer->draw();
    }
}

*/



