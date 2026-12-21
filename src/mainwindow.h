<<<<<<< HEAD

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>

class QPushButton;
class QStackedWidget;
class QLabel;
class QFrame;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QStackedWidget *pages = nullptr;

    QWidget *sidebar = nullptr;
    QLabel *pageTitle = nullptr;
    QLabel *pageSubtitle = nullptr;

    QPushButton *dashboardButton = nullptr;
    QPushButton *performanceButton = nullptr;
    QPushButton *processButton = nullptr;
    QPushButton *storageButton = nullptr;
    QPushButton *systemInfoButton = nullptr;
    QPushButton *aboutButton = nullptr;

    QList<QPushButton *> navigationButtons;

    void setupUi();
    void setupConnections();

    void setActiveButton(QPushButton *activeButton);
    void updatePageHeader(int index);
};

#endif
=======

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);
};

#endif
>>>>>>> d740603 (Updated Advanced System Monitor)
