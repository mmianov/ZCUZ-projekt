#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include <QKeyEvent>
#include "gameview.h"
#include "game.h"

/**
 * @brief Class responsible for receiving user input and relaying it to other game classes.
 */
class GameController : public QObject {
    Q_OBJECT
public:
    GameController(Game *game, GameView *view);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
    void handleKeyPress(QKeyEvent *event);
    void handleKeyRelease(QKeyEvent *event);

private slots:
    void updateGame();

private:
    Game *m_game;
    GameView *m_view;
    QTimer m_timer;
    QElapsedTimer m_elapsedTimer;
    QSet<int> m_pressedKeys;
};

#endif // GAME_CONTROLLER_H

