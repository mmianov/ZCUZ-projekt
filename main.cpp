#include <QApplication>
#include "gamemodel.h"
#include "gameview.h"
#include "gamecontroller.h"
#include "game.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // może tutaj zrobić obiekt Game, który będzie przyjmował wszystkie 3 obiekty poniżej i spinał je?
    GameModel model;
    GameView view(&model);
    GameController controller(&model, &view);

    Game game(&model, &view, &controller);
    game.start();

    view.show();
    return app.exec();
}
