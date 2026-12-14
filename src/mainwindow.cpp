
#include "mainwindow.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Advanced System Monitor");
    resize(1100, 700);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    QLabel *title = new QLabel("Advanced System Monitor");
    title->setAlignment(Qt::AlignCenter);

    title->setStyleSheet(
        "font-size: 28px;"
        "font-weight: bold;"
        "padding: 20px;"
    );

    QLabel *status = new QLabel(
        "Application initialized successfully."
    );

    status->setAlignment(Qt::AlignCenter);

    layout->addWidget(title);
    layout->addWidget(status);

    setCentralWidget(centralWidget);
}
