#include <QApplication>
#include <cstdlib>
#include <ctime>
#include "XOGame.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    XOGame window;
    window.show();

    return app.exec();
}
