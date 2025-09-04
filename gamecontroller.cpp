#include "gamecontroller.h"
#include <QApplication>
#include "game.h"

/**
 * @brief Constructs a GameController
 *
 * Installs an event filter on the view to capture keyboard input and starts
 * a timer to run the game loop at around 60 FPS.
 *
 * @param game - pointer to the Game instance to control
 * @param view - pointer to the GameView instance
 */
GameController::GameController(Game *game, GameView *view)
    : m_game(game), m_view(view) {
    m_view->installEventFilter(this);

    // make it run around 60 FPS
    m_timer.setInterval(16);
    m_timer.start();
    m_elapsedTimer.start();

    connect(&m_timer, &QTimer::timeout, this, &GameController::updateGame);
}

/**
 * @brief Performs one iteration of the game loop
 *
 * Calculates delta time since last update, reads pressed keys to determine
 * frog movement, sends input to the game, and updates and renders the game.
 */
void GameController::updateGame() {
    float deltaTime = m_elapsedTimer.elapsed() / 1000.0f;
    m_elapsedTimer.restart();

    GameConfig::Direction direction = GameConfig::Direction::STILL;

    if (m_pressedKeys.contains(Qt::Key_W)) direction = GameConfig::Direction::UP;
    else if (m_pressedKeys.contains(Qt::Key_S)) direction = GameConfig::Direction::DOWN;
    else if (m_pressedKeys.contains(Qt::Key_A)) direction = GameConfig::Direction::LEFT;
    else if (m_pressedKeys.contains(Qt::Key_D)) direction = GameConfig::Direction::RIGHT;

    m_game->receiveControllerFrogInput(direction);

    m_game->callUpdate(deltaTime);
    m_game->callRender();
}

/**
 * @brief Event filter to handle key press and release events
 *
 * Captures input events from the view. Updates internal key state tracking.
 *
 * @param obj - the object receiving the event
 * @param event - the event to filter
 * @return true if the event was handled, false otherwise
 */
bool GameController::eventFilter(QObject *obj, QEvent *event) {
    if (event->type() == QEvent::KeyPress) {
        handleKeyPress(static_cast<QKeyEvent *>(event));
        return true;
    }
    else if (event->type() == QEvent::KeyRelease) {
        handleKeyRelease(static_cast<QKeyEvent *>(event));
        return true;
    }
    return QObject::eventFilter(obj, event);
}


/**
 * @brief Handles a key press event
 *
 * Adds the pressed key to the internal set of currently pressed keys.
 *
 * @param event - pointer to the key event
 */
void GameController::handleKeyPress(QKeyEvent *event) {
    m_pressedKeys.insert(event->key());
}

/**
 * @brief Handles a key release event
 *
 * Removes the released key from the internal set of currently pressed keys.
 *
 * @param event - pointer to the key event
 */
void GameController::handleKeyRelease(QKeyEvent *event) {
    m_pressedKeys.remove(event->key());
}


