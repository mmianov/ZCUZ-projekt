#include "gamemap.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>

GameMap::GameMap() {}

static LaneType stringToLaneType(const QString& str) {
    if (str.compare("Grass", Qt::CaseInsensitive) == 0)
        return LaneType::Grass;
    else if (str.compare("Road", Qt::CaseInsensitive) == 0)
        return LaneType::Road;

    throw std::runtime_error("Invalid lane type in config file: " + str.toStdString());
}


static LanePosition stringToLanePosition(const QString& str) {
    if (str == "GRASS_BOTTOM")     return LanePosition::GRASS_BOTTOM;
    if (str == "GRASS_LOWER_MID")  return LanePosition::GRASS_LOWER_MID;
    if (str == "GRASS_UPPER_MID")  return LanePosition::GRASS_UPPER_MID;
    if (str == "GRASS_TOP")        return LanePosition::GRASS_TOP;
    if (str == "ROAD_BOTTOM")      return LanePosition::ROAD_BOTTOM;
    if (str == "ROAD_MID")         return LanePosition::ROAD_MID;
    if (str == "ROAD_TOP")         return LanePosition::ROAD_TOP;

    throw std::runtime_error("Invalid lane position in config file");
}


static DifficultyType stringToDifficulty(const QString& str) {
    if (str.compare("Easy", Qt::CaseInsensitive) == 0) return DifficultyType::Easy;
    if (str.compare("Medium", Qt::CaseInsensitive) == 0) return DifficultyType::Medium;
    if (str.compare("Hard", Qt::CaseInsensitive) == 0) return DifficultyType::Hard;

    throw std::runtime_error("Invalid DifficultyType: " + str.toStdString());
}



void GameMap::loadMapLayoutConfig(const QString& configFile) {
    QFile file(configFile);
    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error(("Failed to open map layout config file"));
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);

    if (!doc.isArray()) {
        throw std::runtime_error("JSON Map layout should be an array at root");
    }

    QJsonArray lanesArray = doc.array();
    m_lanes.clear();

    for (const auto& laneValue : lanesArray) {
        if (!laneValue.isObject()) {
            throw std::runtime_error("Invalid JSON element: expected object for lane.");
        }

        QJsonObject laneObj = laneValue.toObject();
        if (!laneObj.contains("type") || !laneObj.contains("position") ||
            !laneObj.contains("yBackgroundCoordinte") || !laneObj.contains("yObjectCoordinate")) {
            throw std::runtime_error("Missing required keys in lane definition.");
        }

        LaneConfig lane;
        lane.type = stringToLaneType(laneObj["type"].toString());
        lane.position = stringToLanePosition(laneObj["position"].toString());
        lane.yBackgroundCoordinte = laneObj["yBackgroundCoordinte"].toInt();
        lane.yObjectCoordinate   = laneObj["yObjectCoordinate"].toInt();

        m_lanes.push_back(lane);
    }

    m_numOfLanes = static_cast<int>(m_lanes.size());
    qDebug() << "Loaded" << m_numOfLanes << "lanes from" << configFile;
}


void GameMap::loadLevelDifficultyConfig(const QString& configFile) {
    QFile file(configFile);
    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error(("Failed to open difficulty config file"));
    }

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        throw std::runtime_error("JSON parse error: " + parseError.errorString().toStdString());
    }

    if (!doc.isObject()) {
        throw std::runtime_error("Difficulty config JSON root must be an object!");
    }

    QJsonObject rootObj = doc.object();
    m_difficultyConfigs.clear();

    for (auto it = rootObj.begin(); it != rootObj.end(); ++it) {
        QString diffName = it.key();
        DifficultyType diffType = stringToDifficulty(diffName);

        if (!it->isObject()) {
            throw std::runtime_error("Difficulty entry is not an object: " + diffName.toStdString());
        }

        QJsonObject diffObj = it->toObject();

        if (!diffObj.contains("min_cars_per_lane") || !diffObj.contains("max_cars_per_lane") ||
            !diffObj.contains("min_speed") || !diffObj.contains("max_speed")||
            !diffObj.contains("min_boosters") || !diffObj.contains("max_boosters")||
            !diffObj.contains("min_obstacles") || !diffObj.contains("max_obstacles")||
            !diffObj.contains("lives")) {
            throw std::runtime_error("Missing required keys in difficulty definition.");
        }

        levelDifficultyConfig cfg;
        cfg.difficulty     = diffType;
        cfg.minCarsPerLane = diffObj["min_cars_per_lane"].toInt();
        cfg.maxCarsPerLane = diffObj["max_cars_per_lane"].toInt();
        cfg.minSpeed       = diffObj["min_speed"].toInt();
        cfg.maxSpeed       = diffObj["max_speed"].toInt();
        cfg.minBoosters    = diffObj["min_boosters"].toInt();
        cfg.maxBoosters    = diffObj["max_boosters"].toInt();
        cfg.minObstacles   = diffObj["min_obstacles"].toInt();
        cfg.maxObstacles   = diffObj["max_obstacles"].toInt();
        cfg.lives          = diffObj["lives"].toInt();

        m_difficultyConfigs[diffType] = cfg;
    }

}



void GameMap::debug_printDifficultyConfig(DifficultyType difficulty){
    auto cfg = getDifficultyConfig(difficulty);
    qDebug() << "Config:"
             << "Cars per lane:" << cfg.minCarsPerLane << "-" << cfg.maxCarsPerLane
             << "Speed:" << cfg.minSpeed << "-" << cfg.maxSpeed
             << "Boosters:" << cfg.minBoosters << "-" << cfg.maxBoosters
             << "Obstacles:" << cfg.minObstacles << "-" << cfg.maxObstacles
             << "Lives:" << cfg.lives;

}


std::vector<int> GameMap::getRoadSpawnPoints(){
    std::vector<int> spawnPoints;
    foreach (LaneConfig lane, m_lanes) {
        if (lane.type == LaneType::Road) {
            spawnPoints.push_back(lane.yObjectCoordinate);
        }
    }
    return spawnPoints;
}


std::vector<int> GameMap::getGrassSpawnPoints(){
    std::vector<int> spawnPoints;
    foreach (LaneConfig lane, m_lanes) {
        if (lane.type == LaneType::Grass) {
            spawnPoints.push_back(lane.yObjectCoordinate);
        }
    }
    return spawnPoints;
}


std::vector<int> GameMap::getRoadRenderCoordinates(){
    std::vector<int> renderCoordinates;
    foreach (LaneConfig lane, m_lanes) {
        if (lane.type == LaneType::Road) {
            renderCoordinates.push_back(lane.yBackgroundCoordinte);
        }
    }
    return renderCoordinates;
}

// delete if not used
std::vector<int> GameMap::getGrassRenderCoordinates(){
    std::vector<int> renderCoordinates;
    foreach (LaneConfig lane, m_lanes) {
        if (lane.type == LaneType::Grass) {
            renderCoordinates.push_back(lane.yBackgroundCoordinte);
        }
    }
    return renderCoordinates;
}


