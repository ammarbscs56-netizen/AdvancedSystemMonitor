
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QStackedWidget;
class QPushButton;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QStackedWidget *pages;

    QPushButton *dashboardButton;
    QPushButton *processButton;

    void setupUi();
    void setupConnections();
};

#endif
