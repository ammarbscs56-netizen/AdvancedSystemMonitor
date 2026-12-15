
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>

class QPushButton;
class QStackedWidget;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QStackedWidget *pages;

    QPushButton *dashboardButton;
    QPushButton *performanceButton;
    QPushButton *processButton;
    QPushButton *storageButton;
    QPushButton *systemInfoButton;
    QPushButton *aboutButton;

    QList<QPushButton *> navigationButtons;

    void setupUi();
    void setupConnections();
    void setActiveButton(QPushButton *activeButton);
};

#endif
    