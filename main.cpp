#include <QApplication>
#include "gamemodel.h"
#include "gameview.h"
#include "gamecontroller.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    GameModel model;
    GameView view(&model);
    GameController controller(&model, &view);

    view.show();
    return app.exec();
}
