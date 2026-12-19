
#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("Advanced System Monitor");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("Advanced System Monitor");

    MainWindow window;
    window.show();

    return app.exec();
}
