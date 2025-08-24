#include "game.h"
#include "frog.h"
#include "carmanager.h"
#include "gameobjectobserver.h"
#include "gamemap.h"
#include "obstaclemanager.h"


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

    // booster manager




    std::vector<int> roadRenderCoordinates = map->getRoadRenderCoordinates();
    m_view->addTextureToScene(roadRenderCoordinates, ":/assets/Road4.png", true);

    std::vector<int> grassRenderCoordinates = map->getGrassRenderCoordinates();
    qDebug() << "Grass Render Coordinates: " << grassRenderCoordinates;
    //m_view->addTextureToScene(grassRenderCoordinates, ":/assets/Grass.png");
    // to może do usunięcia - trawa jest renderowana jako background


    qDebug() << "grassSpawnPoints: " << grassSpawnPoints;







    //qDebug() << roadSpawnPoints;

    // [1] DO ZROBIENIA: aktualizacja metod w GameModel odpowiadających za kolizje i update
    //  -> jak zrobić frog->update() nie przekazując carManagera na potrzeby detekcji kolizji? a może właśnie przekazać?...
    // FIX: na ten moment logika jest częściowo w Game: może potem się to zmieni


    // [2] DO ZROBIENIA: nie spawnują się samochody, pewnie jest coś nie tak z czytaniem mapy albo spawnowaniem
    // FIX: spawnuja sie, był problem z update()

    // [3] DO ZROBIENIA: samochody się nie updatuja
    // jak będa sie już updatować: trzeba dokońycz spawn z pliku JSON -> DONE
    // FIX: był za mały speed

    // current: ogarnięcie ładowania ulicy i trawy, potem spawny samochodów i kolor + asset żaby i drzew + boosterów







    // [5] DO ZROBIENIA: sprawdzenie kolizji i ogólnie cleanup carManagera: jeśli okej, iść dalej z obstacle i booster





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




}

void Game::callUpdate(float deltaTime){

    // Handle Frog Logic
    QPointF tempFrogCoordinates = m_frog->prepareMove(deltaTime);
    if(GameModel::checkFrogCarCollision(tempFrogCoordinates, m_carManager)){
        m_frog->move(QPointF(
            GameConfig::FROG_STARTING_X,
            GameConfig::FROG_STARTING_Y));
    }
    else if(!GameModel::checkFrogObstacleCollision(tempFrogCoordinates, m_obstacleManager)){
        m_frog->move(tempFrogCoordinates);
    }

    m_carManager->updateObjects(deltaTime);

}

void Game::callRender(){
    m_frog->getObserver()->draw();

    foreach (GameObjectObserver *carObserver, m_carManager->getCarObservers()) {
        carObserver->draw();
    }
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

void Game::receiveControllerFrogInput(GameConfig::Direction direction){
    m_frog->setDirection(direction);
}


void Game::registerModel(GameModel *model){
    m_model = model;
}

void Game::registerView(GameView *view){
    m_view = view;
}


// TODO: docelowo, spawn to może być oddzielna klasa, a GameModel to będzie sama logika/kolizje albo jakiś spinacz ALBO wgl wywale : D


// GameObject

