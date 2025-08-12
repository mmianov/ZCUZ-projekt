#include "gamecontroller.h"
#include <QApplication>
#include "game.h"

GameController::GameController(Game *game, GameView *view)
    : m_game(game), m_view(view) {
    m_view->installEventFilter(this);

    // Make it run around 60 FPS
    m_timer.setInterval(16);
    m_timer.start();
    m_elapsedTimer.start();

    connect(&m_timer, &QTimer::timeout, this, &GameController::updateGame);
}

// Game loop
void GameController::updateGame() {
    float deltaTime = m_elapsedTimer.elapsed() / 1000.0f;
    m_elapsedTimer.restart();

    m_game->callUpdate(deltaTime);
    m_game->callRender();
    //m_view->render();
}

// Event handling
bool GameController::eventFilter(QObject *obj, QEvent *event) {
    if (event->type() == QEvent::KeyPress) {
        handleKeyPress(static_cast<QKeyEvent *>(event));
        return true;
    }
    return QObject::eventFilter(obj, event);
}

// Key press handling
void GameController::handleKeyPress(QKeyEvent *event) {
    int dx = 0, dy = 0;
    GameConfig::Direction direction;

    switch (event->key()) {
    case Qt::Key_W: direction = GameConfig::Direction::UP; break;
    case Qt::Key_S: direction = GameConfig::Direction::DOWN; break;
    case Qt::Key_A: direction = GameConfig::Direction::LEFT; break;
    case Qt::Key_D: direction = GameConfig::Direction::RIGHT; break;
    default:
        direction = GameConfig::Direction::STILL;
    }
    m_game->receiveControllerFrogInput(direction);
    //m_model->setFrogDirection(direction);
}



// LEGACY

/*
#include "gamecontroller.h"
#include <QApplication>

GameController::GameController(GameModel *model, GameView *view)
    : m_model(model), m_view(view) {
    m_view->installEventFilter(this);

    // Make it run around 60 FPS
    m_timer.setInterval(16);
    m_timer.start();
    m_elapsedTimer.start();

    connect(&m_timer, &QTimer::timeout, this, &GameController::updateGame);
}

// Game loop
void GameController::updateGame() {
    float deltaTime = m_elapsedTimer.elapsed() / 1000.0f;
    m_elapsedTimer.restart();

    m_model->update(deltaTime);
    m_view->render();
}

// Event handling
bool GameController::eventFilter(QObject *obj, QEvent *event) {
    if (event->type() == QEvent::KeyPress) {
        handleKeyPress(static_cast<QKeyEvent *>(event));
        return true;
    }
    return QObject::eventFilter(obj, event);
}

// Key press handling
void GameController::handleKeyPress(QKeyEvent *event) {
    int dx = 0, dy = 0;
    GameConfig::Direction direction;

    switch (event->key()) {
    case Qt::Key_W: direction = GameConfig::Direction::UP; break;
    case Qt::Key_S: direction = GameConfig::Direction::DOWN; break;
    case Qt::Key_A: direction = GameConfig::Direction::LEFT; break;
    case Qt::Key_D: direction = GameConfig::Direction::RIGHT; break;
    default:
        direction = GameConfig::Direction::STILL;
    }
    m_model->setFrogDirection(direction);
}


*/
