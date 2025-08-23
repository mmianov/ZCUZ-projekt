#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include <QKeyEvent>
#include "gamemodel.h"
#include "gameview.h"
#include "game.h"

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


// LEGACY


/*
#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include <QKeyEvent>
#include "gamemodel.h"
#include "gameview.h"
#include "game.h"

class GameController : public QObject {
    Q_OBJECT
public:
    GameController(GameModel *model, GameView *view);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
    void handleKeyPress(QKeyEvent *event);

private slots:
    void updateGame();

private:
    GameModel *m_model;
    GameView *m_view;
    QTimer m_timer;
    QElapsedTimer m_elapsedTimer;
};

#endif // GAME_CONTROLLER_H
 */
