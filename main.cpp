#include <QApplication>
// #include "gamemodel.h"
#include "gamecontroller.h"
#include "game.h"
// #include "gameview.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    GameModel model;
    GameView view;
    Game game(&model, &view);

    GameController controller(&game, &view);

    game.start();
    view.show();
    return app.exec();
}
