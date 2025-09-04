#include "game.h"
#include "frog.h"
#include "carmanager.h"
#include "gameobjectobserver.h"
#include "gamemap.h"
#include "obstaclemanager.h"
#include "boostermanager.h"



Game::Game(GameModel *model, GameView *view)
    : m_model(model), m_view(view), m_map(nullptr), m_frog(nullptr), m_carManager(nullptr),
    m_obstacleManager(nullptr), m_boosterManager(nullptr) {
}


/**
 * @brief Starts the game by initializing the map and its configurations as well as all the objects in the game.
 *
 */
void Game::start(){

    GameMap *map = new GameMap();
    map->loadLevelDifficultyConfig(":/config/difficulty.json");
    map->loadMapLayoutConfig(":/config/map_specs.json");
    m_map = map;

    map->setCurrentLevelDifficulty(DifficultyType::Easy);
    map->debug_printDifficultyConfig(map->getCurrentLevelDifficulty());

    levelDifficultyConfig currentConfig = m_map->getDifficultyConfig(m_map->getCurrentLevelDifficulty());
    std::vector<LaneConfig> lanes = m_map->getLanes();
    std::vector<int> carSpawnPoints = m_map->getRoadSpawnPoints();
    std::vector<int> grassSpawnPoints = m_map->getGrassSpawnPoints();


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

    std::vector<int> roadRenderCoordinates = m_map->getRoadRenderCoordinates();
    m_view->addTextureToScene(roadRenderCoordinates, ":/assets/Road4.png", true);
}

/**
 * @brief Updates the game state for a single frame.
 *
 * This method is called every game loop iteration and handles
 * all game logic updates, including frog movement, collision
 * checks, booster effects and level progress.
 *
 * @param deltaTime - time elapsed since last update
 */
void Game::callUpdate(float deltaTime){

    if (m_isGameOver) return;

    // Handle Frog Logic
    QPointF tempFrogCoordinates = m_frog->prepareMove(deltaTime);
    if(GameModel::checkFrogCarCollision(tempFrogCoordinates, m_carManager)){
        m_frog->setLives(m_frog->getLives()-1);
        m_view->updateLives(m_frog->getLives());

        if (m_frog->getLives() <= 0) {
            handleGameOver();
            return;
        }

        m_frog->move(QPointF(
            GameConfig::FROG_STARTING_X,
            GameConfig::FROG_STARTING_Y));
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
            m_frog->setLives(m_frog->getLives() + 1);
            m_view->updateLives(m_frog->getLives());
            m_boosterManager->removeActiveBooster(activeBooster);
        }
        if(activeBooster == GameConfig::boosterType::LIGHTNING) {
            m_frog->setSpeed(GameConfig::FROG_BOOST_SPEED);
            m_boosterManager->removeActiveBooster(activeBooster);
        }

        if(activeBooster == GameConfig::boosterType::SLOW) {
            m_carManager->setCarsSpeed(GameConfig::CAR_SLOWDOWN_SPEED);
            m_boosterManager->removeActiveBooster(activeBooster);
        }
    }

    // Handle Level logic
    if (checkLevelFinished()) {
        m_level++;
        m_view->updateLevel(m_level);
        reloadMap();

        m_frog->move(QPointF(
            GameConfig::FROG_STARTING_X,
            GameConfig::FROG_STARTING_Y));
    }

}

/**
 * @brief Calls drawing method on observers for moveable objects.
 *
 * @note Boosters are considered moveable objects because after picking them up their position changes to outside the map.
 */
void Game::callRender(){
    m_frog->getObserver()->draw();

    foreach (GameObjectObserver *carObserver, m_carManager->getCarObservers()) {
        carObserver->draw();
    }

    foreach (GameObjectObserver *boosterObserver, m_boosterManager->getBoosterObservers()) {
        boosterObserver->draw();
    }
}


/**
 * @brief Receives Frog direction from GameController.
 * @param direction - direction as defined in GameConfig.
 */
void Game::receiveControllerFrogInput(GameConfig::Direction direction){
    m_frog->setDirection(direction);
}


/**
 * @brief Checks if Frog is above the map to finish current level.
 * @return true if level finished, false otherwise
 */
bool Game::checkLevelFinished(){
    if(m_frog->getY() < 0) {
        qDebug() << "Level Finished";
        return true;
    }
    return false;
}


/**
 * @brief Reloads map for new level.
 *
 * This method clears current Boosters, reloads booster position and type, restores Car speed if cars were slowed,
 * sets Frog speed, spawns new Obstacles and increases speed of each Car.
 *
 */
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


/**
 * @brief Calls GameView 'Game Over' screen and sets m_isGameOver to true.
 */
void Game::handleGameOver() {
    if (m_isGameOver) return;
    m_isGameOver = true;
    m_view->showGameOverScreen([this]() { restartGame(); });
}

/**
 * @brief Resets the game for player to play from the beginning.
 *
 * This method sets level to 1, reset frog lives, position speed to default values, clears and changed boosters and sets random speed
 * (as specified in config file) for all cars.
 *
 * @note Currently, carManager calls resetCarsSpeed() which means speed of each Car will be different from the first game
 * where all cars going in the same direction had the same speed.
 *
 */
void Game::restartGame() {
    // reset level
    m_level = 1;
    m_view->updateLevel(1);

    // reset frog
    m_frog->setLives(GameConfig::FROG_LIVES);
    m_view->updateLives(GameConfig::FROG_LIVES);

    m_frog->setSpeed(GameConfig::FROG_SPEED);
    m_frog->move(QPointF(GameConfig::FROG_STARTING_X, GameConfig::FROG_STARTING_Y));

    // clear boosters
    m_boosterManager->clearActiveBoosterTypes();
    m_boosterManager->changeBoosters();

    // reset car speed
    m_carManager->resetCarsSpeed();

    m_isGameOver = false;
}




