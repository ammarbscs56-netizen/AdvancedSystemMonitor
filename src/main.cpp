<<<<<<< HEAD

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
=======
#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}
>>>>>>> d740603 (Updated Advanced System Monitor)
