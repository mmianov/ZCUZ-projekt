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

    // Set Grass background
    m_scene.setBackgroundBrush(QColor(154, 212, 83));

    initLivesDisplay();
    initLevelDisplay();

}


void GameView::initLivesDisplay() {
    QPixmap spriteSheet(":/assets/heart.png");
    QPixmap cropped = spriteSheet.copy(0, 0, 32, 32);

    QGraphicsPixmapItem *heartIcon = new QGraphicsPixmapItem(cropped);
    heartIcon->setPos(10, 10);
    heartIcon->setZValue(1000);
    heartIcon->setOpacity(0.7);
    m_scene.addItem(heartIcon);

    m_livesText = m_scene.addText("3", QFont("Arial", 17));
    m_livesText->setDefaultTextColor(Qt::white);
    m_livesText->setPos(45, 10);
    m_livesText->setZValue(1000);
}

void GameView::updateLives(int lives) {
    m_livesText->setPlainText(QString("%1").arg(lives));
}

void GameView::initLevelDisplay() {

    QPixmap spriteSheet(":/assets/red-flag.png");
    QPixmap cropped = spriteSheet.copy(0, 0, 32, 32);
    QPixmap scaled = cropped.scaled(29, 29, Qt::KeepAspectRatio, Qt::SmoothTransformation);


    QGraphicsPixmapItem *levelIcon = new QGraphicsPixmapItem(scaled);
    levelIcon->setPos(80, 12);
    levelIcon->setZValue(1000);
    levelIcon->setOpacity(0.7);
    m_scene.addItem(levelIcon);

    m_levelText = m_scene.addText("1", QFont("Arial", 17));
    m_levelText->setDefaultTextColor(Qt::white);
    m_levelText->setPos(110, 11);
    m_levelText->setZValue(1000);
}

void GameView::updateLevel(int level) {
    m_levelText->setPlainText(QString("%1").arg(level));
}


void GameView::addFrogToScene(GameObjectObserver *frogObserver){
    m_scene.addItem(frogObserver);
}


void GameView::addObjectsToScene(std::list<GameObjectObserver*> objectObservers){
    foreach (GameObjectObserver *objectObserver, objectObservers) {
        m_scene.addItem(objectObserver);
    }
}


void GameView::addTextureToScene(std::vector<int> textureRenderCoordinates, QString textureFilename, bool rotate){

    QPixmap tile(textureFilename);

    // height and width might need to be swapped because of 90 degrees rotation
    int tileWidth = rotate ? tile.height() : tile.width();

    int numTiles = (GameConfig::GAME_SCREEN_WIDTH + tileWidth) / tileWidth + 1;

    foreach (int spawnPoint, textureRenderCoordinates) {
        for (int i = 0; i < numTiles; i++) {
            int x = i * tileWidth;

            QGraphicsPixmapItem* tileItem = new QGraphicsPixmapItem(tile);
            tileItem->setPos(x, spawnPoint);
            if(rotate){
                tileItem->setRotation(90);
            }
            tileItem->setZValue(-1);

            m_scene.addItem(tileItem);
        }
    }

}








