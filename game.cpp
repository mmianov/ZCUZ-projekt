#include "game.h"
#include "frog.h"
#include "carmanager.h"
#include "gameobjectobserver.h"
#include "gamemap.h"
#include "obstaclemanager.h"
#include "boostermanager.h"


/*
INFO 29.07.2025, 22:19

- przerobiona jest logika gry: wszystko przechodzi przez Game
- Game inicjalizuje obiekty, obserwatorów
- Game ma View: na początku View dodaje obiekty do sceny, a potem Obserwatorzy już sami, po callRender, updatują pozycje przez setPos
- controller woła Game w callUpdate() i callRender() (zammieniki poprzedniej wersji)
- DO ZROBIENIA: po kolei to co poniżej: tworzenie mapy i managerowie (dispatchers) obietków
- DO ZROBIENIA: jak już to będzie siedzieć, trzeba przepisać logikę gry z GameModel: docelowo ta klasa może mieć jakieś mega ogólne rzeczy, a spawny,
kolizje itp. to będzie już w oddzielnych klasach pewnie
- DO ZROBIENIA: ogarnąć też setDirection w kontrolerze, wcześniej to info dawał do modelu, teraz trzeba będzie jakoś to zmienić (przekazać np.
w stylu game.updateFrog -> niby okej, ale mało elegnackie, może np. to będzie triggerować cały update znowu? to z kolei zasobożerne) -> DONE
- DO ZROBIENIA: zmienić, aby GameObject nie dziedzyczł już po QGraphicsRectItem -> DONE
- DO ZROBIENIA: destroy() w GameManagerze
- uwspólnić QList i std::list
- uwspólnić qWarning/throw w przypadku ładowania JSONa
*/


void Game::start(){

    // generacja mapy tutaj
    // change map to be a member
    GameMap *map = new GameMap();
    map->loadLevelDifficultyConfig(":/config/difficulty.json");
    map->loadMapLayoutConfig(":/config/map_specs.json");

    map->setCurrentLevelDifficulty(DifficultyType::Easy);
    map->debug_printDifficultyConfig(map->getCurrentLevelDifficulty());

    levelDifficultyConfig currentConfig = map->getDifficultyConfig(map->getCurrentLevelDifficulty());
    std::vector<LaneConfig> lanes = map->getLanes();
    std::vector<int> carSpawnPoints = map->getRoadSpawnPoints();
    std::vector<int> grassSpawnPoints = map->getGrassSpawnPoints();


    // 2) samochody mają dziwne hitboxy, coś jest nie tak -> naprawiony frog sprite, trzeba naprawić jeszcze samochodwe sprity

    Frog *frog = new Frog();
    GameObjectObserver *frogObserver = new GameObjectObserver(frog->getX(), frog->getY(), 100, 50);
    frogObserver->setSprite(spriteMapper["frog"]);
    frog->attachObserver(frogObserver);
    frog->getObserver()->setScale(0.75);
    m_view->addFrogToScene(frogObserver);
    m_frog = frog;


    CarManager *carManager = new CarManager();
    carManager->setYCoordinateCarSpawnPoints(carSpawnPoints);
    carManager->setCarsSpawnCountRange(currentConfig.minCarsPerLane, currentConfig.maxCarsPerLane);
    carManager->setCarsSpeedRange(currentConfig.minSpeed, currentConfig.maxSpeed);

    carManager->spawnObjects();
    carManager->initObservers();
    m_view->addObjectsToScene(carManager->getCarObservers());
    m_carManager = carManager;


    ObstacleManager *obstacleManager = new ObstacleManager();
    obstacleManager->setYCoordinateObstacleSpawnPoints(grassSpawnPoints);
    obstacleManager->setObstacleSpawnCountRange(currentConfig.minObstacles, currentConfig.maxObstacles);

    obstacleManager->spawnObjects();
    obstacleManager->initObservers();
    m_view->addObjectsToScene(obstacleManager->getObstacleObservers());
    m_obstacleManager = obstacleManager;


    BoosterManager *boosterManager = new BoosterManager();
    boosterManager->setYCoordinateBoosterSpawnPoints(grassSpawnPoints);
    boosterManager->setBoosterSpawnCountRange(currentConfig.minBoosters, currentConfig.maxBoosters);

    boosterManager->spawnObjects();
    boosterManager->initObservers();
    m_view->addObjectsToScene(boosterManager->getBoosterObservers());
    m_boosterManager = boosterManager;

    // zliczanie wyników (tekst)
    // zliczanie żyć żaby (tekst)

    // restart gry (game over)
    // zmiana poziomu gry

    // następnie ekran z wyborem poziomów i przyciskiem play
    // następnie HUD z wyświetleniem żyć, wyników i aktywnych boosterów


    std::vector<int> roadRenderCoordinates = map->getRoadRenderCoordinates();
    m_view->addTextureToScene(roadRenderCoordinates, ":/assets/Road4.png", true);


}

void Game::callUpdate(float deltaTime){

    // Handle Frog Logic
    QPointF tempFrogCoordinates = m_frog->prepareMove(deltaTime);
    if(GameModel::checkFrogCarCollision(tempFrogCoordinates, m_carManager)){
        m_frog->setLives(m_frog->getLives()-1);
        m_view->updateLives(m_frog->getLives());
        m_frog->move(QPointF(
            GameConfig::FROG_STARTING_X,
            GameConfig::FROG_STARTING_Y));
        qDebug() << "Frog lives: " << m_frog->getLives();
    }
    else if(!GameModel::checkFrogObstacleCollision(tempFrogCoordinates, m_obstacleManager)){
        m_frog->move(tempFrogCoordinates);
    }

    // Handle Car update
    m_carManager->updateObjects(deltaTime);

    // Handle Booster usage
    GameModel::checkFrogBoosterCollision(tempFrogCoordinates, m_boosterManager);
    m_boosterManager->setActiveBoosters();
    foreach (GameConfig::boosterType activeBooster, m_boosterManager->getActiveBoosterTypes()) {
        if(activeBooster == GameConfig::boosterType::HEART && m_frog->getLives() < 3) {
            qDebug() << "HEART booster collected!";
            m_frog->setLives(m_frog->getLives() + 1);
            m_view->updateLives(m_frog->getLives());
            m_boosterManager->removeActiveBooster(activeBooster);
            qDebug() << "Frog lives: " << m_frog->getLives();
        }
        if(activeBooster == GameConfig::boosterType::LIGHTNING) {
            qDebug() << "LIGHTNING booster collected!";
            m_frog->setSpeed(GameConfig::FROG_BOOST_SPEED);
            m_boosterManager->removeActiveBooster(activeBooster);
        }

        if(activeBooster == GameConfig::boosterType::SLOW) {
            qDebug() << "SLOW booster collected!";
            m_carManager->setCarsSpeed(GameConfig::CAR_SLOWDOWN_SPEED);
            m_boosterManager->removeActiveBooster(activeBooster);
        }
    }

    // Handle Level logic
    if (checkLevelFinished()) {
        m_level++;
        m_view->updateLevel(m_level);
        reloadMap();

        qDebug() << "Current level:" << m_level;
        m_frog->move(QPointF(
            GameConfig::FROG_STARTING_X,
            GameConfig::FROG_STARTING_Y));
    }

}

void Game::callRender(){
    m_frog->getObserver()->draw();

    foreach (GameObjectObserver *carObserver, m_carManager->getCarObservers()) {
        carObserver->draw();
    }

    foreach (GameObjectObserver *boosterObserver, m_boosterManager->getBoosterObservers()) {
        boosterObserver->draw();
    }
}


void Game::receiveControllerFrogInput(GameConfig::Direction direction){
    m_frog->setDirection(direction);
}


bool Game::checkLevelFinished(){
    if(m_frog->getY() < 0) {
        qDebug() << "Level Finished";
        return true;
    }
    return false;
}

void Game::reloadMap(){

    m_boosterManager->clearActiveBoosterTypes();
    m_boosterManager->changeBoosters();
    m_carManager->restoreCarsSpeed();

    m_frog->setSpeed(GameConfig::FROG_SPEED);

    if (m_level % GameConfig::LEVELS_TO_INCREASE_DIFFICULTY == 0) {
        foreach (int ySpawnPoint, m_obstacleManager->getYCoordinateObstacleSpawnPoints()) {
            Obstacle *newObstacle = m_obstacleManager->spawnAdditionalObstacle(ySpawnPoint);
            GameObjectObserver *newObserver = m_obstacleManager->initSingleObserver(newObstacle);
            m_view->addObjectsToScene(std::list<GameObjectObserver*>{newObserver});
        }
    }

    foreach (Car *car, m_carManager->getCars()) {
        car->setSpeed(car->getSpeed() + GameConfig::CAR_LEVEL_INCREASE_SPEED);
    }




}


void Game::registerModel(GameModel *model){
    m_model = model;
}

void Game::registerView(GameView *view){
    m_view = view;
}


// TODO: docelowo, spawn to może być oddzielna klasa, a GameModel to będzie sama logika/kolizje albo jakiś spinacz ALBO wgl wywale : D



