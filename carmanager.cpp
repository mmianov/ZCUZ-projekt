#include "carmanager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

#include "car.h"
#include "gameconfig.h"
#include "gamemodel.h"



CarManager::CarManager() {
}


void CarManager::readMapLayout(){
    // Get layout from config
    QFile file(":/config/map_layout.json");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Failed to open map layout.";
        return;
    }

    // Read the file and handle errors
    QByteArray jsonData = file.readAll();
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
    file.close();

    if (parseError.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error:" << parseError.errorString();
        return;
    }

    if (!doc.isArray()) {
        qWarning() << "Something went wrong: expected JSON array at top level.";
        return;
    }

    QJsonArray mapArray = doc.array();

    // Get it in JSON format
    for (const QJsonValue &val : mapArray) {
        if (!val.isObject()) continue;

        QJsonObject row = val.toObject();
        QString type = row["type"].toString();
        QString location = row["location"].toString();
        //int id = row["id"].toInt();

        if (type != "lane") continue;

        // Get car specifications
        QJsonObject specs = row["specs"].toObject();

        int carsLeft = specs["carsLeft"].toInt();
        int speedLeft = specs["speedLeft"].toInt();

        // Push data to m_lanes as struct to store it (to later use in spawn method)
        m_lanes.push_back({
            location, carsLeft, speedLeft, "LEFT"
        });

        int carsRight = specs["carsRight"].toInt();
        int speedRight = specs["speedRight"].toInt();

        m_lanes.push_back({
            location, carsRight, speedRight, "RIGHT"
        });
    }

    qDebug() << "[*] carManager.readMapLayout() finished";
}


// DO ZROBIENIA:
/*
- ustawić spawn pointy -> IN PROGRESS (metodą prób i błędów)
- zapiąć CarManagera do Game -> DONE
- zapiąć logike z GameModel pod update poruszających się samochodów -> DONE
- zapiąc obserwatora na CarManagera -> DONE
    -> ogarnąć jak zapiąć obserwatora pod kilka obiektów (samochody)
- zapiąć osberwatora pod GameView
- zrobić PoC samych samochodów (wtedy będzie test Game + Managera + updatwe + GameController + GameView + Obserwatora -
jak to wyjdzie to rinse and repeat reszta Managerów i obserwatorów, docelowo aby wszystko siedziało na mapie tam gdzie trzebaw)

*/


void CarManager::spawnObjects(){


    /*
     nowy spawnObject():
    - musi mieć wgląd w difficulty i map_specs (które dostanie od GameMap)
    - losuje ilość samochodów per linia (z configu rand miedzy min a max)
    - losuje prędkość samochodu (LUB ustawia stałą - może dać to jako flagę)
    - losuje x position dla każdego samochodu na lini (min space albo wgl bez tego)

    */


    // TODO: przenieść to do GameConfig na koniec


    int SPACE_BETWEEN_CARS = 70;

    int TOP_LANE_SPAWN_Y = 100;
    int MIDDLE_LANE_SPAWN_Y = 330;
    int BOTTOM_LANE_SPAWN_Y = 560;


    // TODO: change x spawn points to be randomized and move points to GameConfig

    // Check lanes and spawn Cars according to map layout
    foreach (const LaneCarConfig& lane, m_lanes) {

        // BOTTOM lane, cars travelling left
        if(lane.location == "BOTTOM" && lane.direction == "LEFT") {
            for (int i = 0; i < lane.count; ++i) {
                Car *car = new Car(0, BOTTOM_LANE_SPAWN_Y,
                                    GameConfig::CAR_WIDTH,
                                    GameConfig::CAR_HEIGHT,
                                    lane.speed,
                                    GameConfig::Direction::LEFT);
                m_cars.append(car);
                qDebug() << "appended BOTTOM LEFT";
            }
        }

        // First lane, cars travelling right
        else if(lane.location == "BOTTOM" && lane.direction == "RIGHT") {
            for (int i = 0; i < lane.count; ++i) {
                Car *car = new Car(0, BOTTOM_LANE_SPAWN_Y + SPACE_BETWEEN_CARS,
                                   GameConfig::CAR_WIDTH,
                                   GameConfig::CAR_HEIGHT,
                                   lane.speed,
                                   GameConfig::Direction::RIGHT);
                m_cars.append(car);
                 qDebug() << "appended BOTTOM RIGHT";
            }
        }

        // Second lane, cars travelling left
        else if(lane.location == "MIDDLE" && lane.direction == "LEFT") {
            for (int i = 0; i < lane.count; ++i) {
                Car *car = new Car(0, MIDDLE_LANE_SPAWN_Y,
                                   GameConfig::CAR_WIDTH,
                                   GameConfig::CAR_HEIGHT,
                                   lane.speed,
                                   GameConfig::Direction::LEFT);
                m_cars.append(car);
            }
        }

        // Second lane, cars travelling right
        else if(lane.location == "MIDDLE" && lane.direction == "RIGHT") {
            for (int i = 0; i < lane.count; ++i) {
                Car *car = new Car(0 , MIDDLE_LANE_SPAWN_Y + SPACE_BETWEEN_CARS,
                                   GameConfig::CAR_WIDTH,
                                   GameConfig::CAR_HEIGHT,
                                   lane.speed,
                                   GameConfig::Direction::RIGHT);
                m_cars.append(car);
            }
        }

        // Third lane, cars travelling left
        else if(lane.location == "TOP" && lane.direction == "LEFT") {
            for (int i = 0; i < lane.count; ++i) {
                Car *car = new Car(0, TOP_LANE_SPAWN_Y,
                                   GameConfig::CAR_WIDTH,
                                   GameConfig::CAR_HEIGHT,
                                   lane.speed,
                                   GameConfig::Direction::LEFT);
                m_cars.append(car);
            }
        }

        // Third lane, cars travelling right
        else if(lane.location == "TOP" && lane.direction == "RIGHT") {
            for (int i = 0; i < lane.count; ++i) {
                Car *car = new Car(0, TOP_LANE_SPAWN_Y + SPACE_BETWEEN_CARS,
                                   GameConfig::CAR_WIDTH,
                                   GameConfig::CAR_HEIGHT,
                                   lane.speed,
                                   GameConfig::Direction::RIGHT);
                m_cars.append(car);
            }
        }
    }



    qDebug() << "[*] carManager.spawnObjects() finished";
}


void CarManager::updateObjects(float deltaTime){
    foreach (Car *car, m_cars) {
        // Get the Car position that would be set after this update
        QPointF tempCarCoordinates = car->prepareMove(deltaTime);
        //qDebug() << tempCarCoordinates;
        // Check rules for handling the Car in given position to get its new position
        QPointF newCarPosition = GameModel::checkAndSetCarPosition(tempCarCoordinates);
        //qDebug() << newCarPosition;
        // move the Car to its new position
        car->move(newCarPosition);
       // qDebug() << "Car position: " << car->getX() << ", " << car->getY();
        // call observer
        //car->notify();
    }

}



void CarManager::initObservers(){
    foreach (Car *car, m_cars) {
        GameObjectObserver *carObserver = new GameObjectObserver(car->getX(), car->getY(), car->getWidth(), car->getWidth());

        if(car->getDirection() == GameConfig::Direction::LEFT){
            carObserver->setSprite(spriteMapper["car_pink_left"]);
        }
        else if (car->getDirection() == GameConfig::Direction::RIGHT){
            carObserver->setSprite(spriteMapper["car_pink_right"]);
        }

        car->attachObserver(carObserver);
    }
}


// Get all Observers for Cars held my CarManager
std::list<GameObjectObserver*> CarManager::getCarObservers(){
    std::list<GameObjectObserver*> carObservers;
    foreach (Car *car, m_cars) {
        carObservers.push_back(car->getObserver());
    }
    return carObservers;
}



std::list<Car*> CarManager::getCars(){
    std::list<Car*> cars;
    foreach (Car *car, m_cars) {
        cars.push_back(car);
    }

    // qDebug() << "rozmiar listy: " << cars.size();
    return cars;
}


/*
void GameModel::updateCars(float deltaTime) {
    foreach (Car *car, Car::s_carsManager) {
        // Get the Car position that would be set after this update
        QPointF tempCarCoordinates = car->prepareMove(deltaTime);
        // Check rules for handling the Car in given position to get its new position
        QPointF newCarPosition = checkAndSetCarPosition(tempCarCoordinates);
        // move the Car to its new position
        car->move(newCarPosition);
    }

}

*/


/*
>>> Jak mogą wyglądać spawny?

Klasa MapGenerator będzie generować layout poziomu na początku, np:

[
  { "type": "Grass", "obstacles": 4, boosters: 0 },
  { "type": "Lane", "direction": "Right", "speed": 2.0 },
  { "type": "Lane", "direction": "Left",  "speed": 1.5 },
  { "type": "Grass", "obstacles": 2, boosters: 1 },
  { "type": "Lane", "direction": "Right", "speed": 2.2 },
  { "type": "Lane", "direction": "Left",  "speed": 2.0 },
  { "type": "Grass", "obstacles": 3, boosters: 0 },
  { "type": "Lane", "direction": "Right", "speed": 1.8 },
  { "type": "Lane", "direction": "Left",  "speed": 2.1 },
  { "type": "Grass", "obstacles": 0, boosters: 0 }
]

To będzie zaczytywane do "pamięci" gry jako m_mapLayout czy coś podobnego

Następnie każdy Manager podczas spawnu będzie to parsował i czytał swoje dane




*/


/*
void GameModel::spawnCars(int n){
    // For now, manual spawns
    Car *car1 = new Car(-50 , 100,
                        GameConfig::CAR_WIDTH,
                        GameConfig::CAR_HEIGHT,
                        GameConfig::CAR_SPEED,
                        GameConfig::Direction::RIGHT);

    Car *car2 = new Car(-50 , 150,
                        GameConfig::CAR_WIDTH,
                        GameConfig::CAR_HEIGHT,
                        GameConfig::CAR_SPEED,
                        GameConfig::Direction::LEFT);

    Car::s_carsManager.append(car1);
    Car::s_carsManager.append(car2);

}

 */
