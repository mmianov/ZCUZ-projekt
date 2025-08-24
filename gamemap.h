#ifndef GAMEMAP_H
#define GAMEMAP_H
#include <QString>
#include "gameview.h"

enum class LaneType { Grass, Road };

enum class LanePosition { GRASS_BOTTOM, GRASS_LOWER_MID, GRASS_UPPER_MID, GRASS_TOP,
                              ROAD_BOTTOM, ROAD_MID, ROAD_TOP};

enum class DifficultyType { Easy, Medium, Hard };

struct LaneConfig {
    LaneType type;
    LanePosition position;
    int yBackgroundCoordinte;
    int yObjectCoordinate;
};


struct levelDifficultyConfig {
    DifficultyType difficulty;

    int minCarsPerLane;
    int maxCarsPerLane;

    int minSpeed;
    int maxSpeed;

    int minBoosters;
    int maxBoosters;

    int minObstacles;
    int maxObstacles;

    int lives;
};





// co chce, żeby miała mapa:
/*
- chce zmienić ilość/prędkość samochodów skonfigurowanych na danej ulicy
- chce zmienić czy na danej ulicy samochody jadą w prawo czy w lewo
- chce dostosować dane w zależności od poziomu trudności

Co będzie na stałe w mapie:
- ilość dróg i trawy


*/


class GameMap
{
public:
    GameMap();
    void loadMapLayoutConfig(const QString& configFile);
    void loadLevelDifficultyConfig(const QString& configFile);

    std::vector<LaneConfig> getLanes() {return m_lanes;} // delete?
    std::vector<int> getRoadSpawnPoints();
    std::vector<int> getGrassSpawnPoints();
    std::vector<int> getRoadRenderCoordinates();
    std::vector<int> getGrassRenderCoordinates();

    DifficultyType getCurrentLevelDifficulty() {return m_currentDifficulty;}
    void setCurrentLevelDifficulty(DifficultyType difficulty) {m_currentDifficulty = difficulty;}

    levelDifficultyConfig getDifficultyConfig(DifficultyType difficulty){return m_difficultyConfigs[difficulty];}

    void createMap(GameView *view);

    // debug
    void debug_printDifficultyConfig(DifficultyType difficulty);

private:
    std::vector<LaneConfig> m_lanes;
    DifficultyType m_currentDifficulty;
    std::map<DifficultyType, levelDifficultyConfig> m_difficultyConfigs;
    int m_numOfCars;
    int m_numOfBoosters;
    int m_numOfObstacles;
    int m_numOfLanes; //?

};

#endif // GAMEMAP_H
