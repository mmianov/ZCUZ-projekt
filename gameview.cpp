#include "gameview.h"
#include <Qt>
#include <qbrush.h>
#include <QRectF>
#include <QVBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QGraphicsProxyWidget>
#include "gameconfig.h"

/**
 * @brief Constructs a GameView
 *
 * Initializes the QGraphicsView and its scene. Sets scene and view dimensions
 * to match the game's logical units, disables scrolling, and sets a background color.
 * Also initializes the lives display and level display UI elements.
 *
 * @param parent - optional parent widget for the QGraphicsView. Can be nullptr.
 */
GameView::GameView(QWidget *parent)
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


/**
 * @brief Initializes components responsible for displaying Frog lives.
 */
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


/**
 * @brief Updates text component responsible for the number of lives.
 * @param lives - integer number of lives to set
 */
void GameView::updateLives(int lives) {
    m_livesText->setPlainText(QString("%1").arg(lives));
}


/**
 * @brief Initializes components responsible for displaying game level.
 */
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

/**
 * @brief Updates text component responsible for the level number.
 * @param level - integer number of level to set
 */
void GameView::updateLevel(int level) {
    m_levelText->setPlainText(QString("%1").arg(level));
}


/**
 * @brief Adds Frog observer to the scene.
 * @param frogObserver - pointer to GameObjectObserver object
 *
 * @note This method could possibly be retired by addObjectsToScene() method.
 */
void GameView::addFrogToScene(GameObjectObserver *frogObserver){
    m_scene.addItem(frogObserver);
}

/**
 * @brief Adds observers to the scene.
 * @param vector of pointers to GameObjectObserver
 */
void GameView::addObjectsToScene(std::list<GameObjectObserver*> objectObservers){
    foreach (GameObjectObserver *objectObserver, objectObservers) {
        m_scene.addItem(objectObserver);
    }
}

/**
 * @brief Adds a texture to the scene at specified vertical positions.
 *
 * This method tiles a texture horizontally across the scene width at multiple vertical positions.
 * Optionally, the texture can be rotated 90 degrees.
 *
 * @param textureRenderCoordinates - vector of Y coordinates where the texture should be rendered (top-left corner).
 * @param textureFilename - path to the texture image file (QPixmap-compatible).
 * @param rotate - if true, the texture is rotated 90 degrees before being added to the scene.
 */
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


/**
 * @brief Displays the game over screen with a restart button.
 * @param restartCallback - a function to call when the player clicks the "Play again" button
 *
 * @note Previous game over items (text and button) are removed before adding
 *       new ones to prevent crashes from dangling pointers.
 */
void GameView::showGameOverScreen(std::function<void()> restartCallback) {
    // remove previous items if they exist (to prevent program crash over trying to delete a deleted object)
    if (m_gameOverText) {
        m_scene.removeItem(m_gameOverText);
        m_gameOverText = nullptr;
    }
    if (m_restartButtonProxy) {
        m_scene.removeItem(m_restartButtonProxy);
        m_restartButtonProxy = nullptr;
    }

    m_gameOverText = m_scene.addText("GAME OVER", QFont("Arial", 48, QFont::Bold));
    m_gameOverText->setDefaultTextColor(Qt::white);
    m_gameOverText->setPos(GameConfig::GAME_SCREEN_WIDTH / 2 - 200,
                           GameConfig::GAME_SCREEN_HEIGHT / 2 - 100);
    m_gameOverText->setZValue(2000);

    QPushButton* restartButton = new QPushButton("Play again");
    restartButton->setFixedSize(120, 50);

    m_restartButtonProxy = m_scene.addWidget(restartButton);
    m_restartButtonProxy->setZValue(2000);
    m_restartButtonProxy->setPos(GameConfig::GAME_SCREEN_WIDTH / 2 - 60,
                                 GameConfig::GAME_SCREEN_HEIGHT / 2);

    // connect button to restart callback
    connect(restartButton, &QPushButton::clicked, [this, restartCallback]() {
        if (m_gameOverText) {
            m_scene.removeItem(m_gameOverText);
            m_gameOverText = nullptr;
        }
        if (m_restartButtonProxy) {
            m_scene.removeItem(m_restartButtonProxy);
            m_restartButtonProxy = nullptr;
        }
        restartCallback();
    });
}











