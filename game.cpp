#include "game.h"
#include "frog.h"
#include "gameobjectobserver.h"

void Game::start(){

    // Spawn necessary game objects (for now without spawning class)
    Frog *frog = new Frog();
    GameObjectObserver *frogObserver = new GameObjectObserver(frog->getWidth(), frog->getHeight());
    frog->attachObserver(frogObserver);

    // [STWORZENIE MAPY]
    // init mapGenerator
    // mapGenerator.init() : tworzy mape

    // [INICJALIZACJA OBIEKTÓW GRY]
    // init frogManager: tworzy żabę

    // init carManager
    // init obstacleManager
    // init boosterManager

    // carManager.spawnCars() : tworzy obiekty samochodów, które przechowuje, umieszcza je na mapie
    // obstacleManager.spawnObstacles()
    // boosterManager.spawnBoosters()

    // [INICJALIZACJA OBSERWATORÓW]
    // init frogObserver
    // frogManager.attach(frogObserver)

    // init carManagerObserver
    // carManager.attach(carManagerObserver)

    // [...]

    // [INICJALIZACJA GAME SCENE]
    // [!] pytanie: czy jeśli observer będzie dodany do sceny, a potem update() zmieni jego x,y, to czy to się samo odświeży?
    // view.addFrog(frogObserver) : GameView posiada liste <list> l_observers do której dodaje
    // view.addCars(carManagerObserver)
    // [...]




    // Spawn Cards (todo: change for spawning classes/dispachers)
    m_model->spawnCars(3);
    m_model->spawnObstacles(3);


}

/*
void callUpdate(deltaTime) {
    frogManager.update(): każdy z updatów zmienia wartości logiczne i notyfikuje obserwatora
    carManager.update()
    obstacleManager.update()
    boosterManager.update()
    [...]

}

void callRender(){
    frogObserver.draw()
    [..]
}


    m_model->update(deltaTime);
    ZAMIANA na: game.callUpdate()

    m_view->render();
    ZAMIANA na: game.callRender()


*/


// TODO: docelowo, spawn to może być oddzielna klasa, a GameModel to będzie sama logika/kolizje albo jakiś spinacz ALBO wgl wywale : D
