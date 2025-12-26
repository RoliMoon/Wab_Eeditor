#include "mainwewindow.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWEWindow WEWindow;
    WEWindow.show();
    return app.exec();
}
