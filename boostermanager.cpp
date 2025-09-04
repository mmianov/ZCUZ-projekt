#include "boostermanager.h"
#include "booster.h"
#include "gameutils.h"


BoosterManager::BoosterManager() {}

/**
 * @brief Spawns Booster object according to defined max and min values.
 *
 * Boosters are spawned at random X coordinates and can overlap, Y spawn coodinates are defined in configuration file.
 * Each Booster is given a random type.
 *
 */
void BoosterManager::spawnObjects(){
    foreach (int spawnPointYCoordinate, m_boostersSpawnYCoordinates) {
        int boosterNum = GameUtils::getRandomValue(m_boostersMinSpawnCount, m_boostersMaxSpawnCount);

        std::vector<int> xSpawnPoints = GameUtils::getRandomXCoordinates(GameConfig::GAME_UNITS_WIDTH, boosterNum, GameConfig::BOOSTER_WIDTH);

        foreach (int xSpawnPoint, xSpawnPoints) {

            GameConfig::boosterType boosterType =  GameUtils::getRandomBoosterType();
            auto size = GameConfig::getBoosterSize(boosterType);
            int offset = (boosterType == GameConfig::boosterType::LIGHTNING) ? 10 : 0;

            Booster *booster = new Booster(xSpawnPoint, spawnPointYCoordinate - offset,
                                           size.width, size.height,
                                           boosterType);
            m_boosters.append(booster);
            qDebug() << "booster spawned at: " << booster->getX() << ", " << booster->getY();
    }
    qDebug() << "[*] boosterManager.spawnObjects() finished";
    }
}


/**
 * @brief Initializes observers for Car objects.
 */
void BoosterManager::initObservers(){
    foreach (Booster *booster, m_boosters) {
        GameObjectObserver *boosterObserver = new GameObjectObserver(booster->getX(), booster->getY(), booster->getWidth(), booster->getHeight());
        QString spriteKey = GameUtils::getBoosterSpriteKey(booster->getType());
        boosterObserver->setSprite(spriteMapper[spriteKey]);
        booster->attachObserver(boosterObserver);
    }
}


/**
 * @brief Updates the position of each Booster object
 * @param deltaTime - time elapsed since last update
 *
 * @note Currently not in use, implemented because BoosterManager inherits from abstract class.
 */
void BoosterManager::updateObjects(float deltaTime){
    qDebug() << "update";
}


/**
 * @brief Gets observers from all the Boosters in m_boosters.
 * @return vector of pointers to GameObjectObserver
 */
std::list<GameObjectObserver*> BoosterManager::getBoosterObservers(){
    std::list<GameObjectObserver*> boosterObservers;
    foreach (Booster *booster, m_boosters) {
        boosterObservers.push_back(booster->getObserver());
    }
    return boosterObservers;
}


/**
 * @brief Checks all Boosters to see if any got activated. If so, adds given boosterType to m_activeBoosterTypes.
 */
void BoosterManager::setActiveBoosters(){
    foreach (Booster *booster, m_boosters) {
        // if booster is active and is not yet in m_activeBoosterTypes
        if(booster->getIfCurrentlyUsed() && !checkIfBoosterActive(booster->getType())){
            m_activeBoosterTypes.push_back(booster->getType());
            // deactivate the flag on Booster object to avoid storing it every update
            booster->setIfCurrentlyUsed(false);
        }
    }
}


/**
 * @brief Checks if given boosterType is already active.
 * @param type - boosterType as defined in GameConfig
 * @return true if active, false otherwise
 */
bool BoosterManager::checkIfBoosterActive(GameConfig::boosterType type){
    foreach (GameConfig::boosterType activeBoosterType, m_activeBoosterTypes) {
        if(type == activeBoosterType) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Removes given boosterType from m_activeBoosterTypes
 * @param type - boosterType as defined in GameConfig
 */
void BoosterManager::removeActiveBooster(GameConfig::boosterType type) {
    m_activeBoosterTypes.remove(type);
}


/**
 * @brief Changes type and position of each Booster.
 */
void BoosterManager::changeBoosters(){
    // change type and change position
    foreach (Booster *booster, m_boosters) {
        // change Booster type
        GameConfig::boosterType boosterType =  GameUtils::getRandomBoosterType();
        booster->setType(boosterType);

        // change Booster type sprite key
        QString spriteKey = GameUtils::getBoosterSpriteKey(booster->getType());
        booster->getObserver()->setSprite(spriteMapper[spriteKey]);

        // adjust size
        auto size = GameConfig::getBoosterSize(boosterType);
        booster->setSize(size.width, size.height);

        // change x,y position to a new random position and adjust y offset
        int xSpawnPoint = GameUtils::getRandomXCoordinates(GameConfig::GAME_UNITS_WIDTH, 1, GameConfig::BOOSTER_WIDTH).front();
        int index = GameUtils::getRandomValue(0, getYCoordinateBoosterSpawnPoints().size() - 1);
        int ySpawnPoint = getYCoordinateBoosterSpawnPoints()[index];
        int offset = (boosterType == GameConfig::boosterType::LIGHTNING) ? 10 : 0;

        booster->move(QPointF(xSpawnPoint, ySpawnPoint - offset));
        //qDebug() << "booster moved to: " << booster->getX() << ", " <<  ySpawnPoint - offset;

    }
}


