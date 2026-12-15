
#include "mainwindow.h"

#include "../ui/dashboard.h"
#include "../ui/process_page.h"

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
    setupConnections();
}

void MainWindow::setupUi()
{
    setWindowTitle("Advanced System Monitor");
    resize(1100, 700);

    // Main container
    QWidget *centralWidget = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // Sidebar
    QWidget *sidebar = new QWidget();
    sidebar->setFixedWidth(200);
    sidebar->setStyleSheet("background-color: #202938;");

    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);

    QLabel *appTitle = new QLabel("SYSTEM MONITOR");
    appTitle->setAlignment(Qt::AlignCenter);
    appTitle->setStyleSheet(
        "color: white;"
        "font-size: 16px;"
        "font-weight: bold;"
        "padding: 15px;"
    );

    dashboardButton = new QPushButton("Dashboard");
    processButton = new QPushButton("Processes");

    QString buttonStyle =
        "QPushButton {"
        "color: white;"
        "background-color: #344256;"
        "padding: 12px;"
        "text-align: left;"
        "border: none;"
        "}"
        "QPushButton:hover {"
        "background-color: #465a73;"
        "}";

    dashboardButton->setStyleSheet(buttonStyle);
    processButton->setStyleSheet(buttonStyle);

    sidebarLayout->addWidget(appTitle);
    sidebarLayout->addWidget(dashboardButton);
    sidebarLayout->addWidget(processButton);
    sidebarLayout->addStretch();

    // Page container
    pages = new QStackedWidget();

    Dashboard *dashboard = new Dashboard();
    ProcessPage *processPage = new ProcessPage();

    pages->addWidget(dashboard);
    pages->addWidget(processPage);

    // Main layout
    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(pages);

    setCentralWidget(centralWidget);
}

void MainWindow::setupConnections()
{
    connect(dashboardButton, &QPushButton::clicked, this, [this]()
    {
        pages->setCurrentIndex(0);
    });

    connect(processButton, &QPushButton::clicked, this, [this]()
    {
        pages->setCurrentIndex(1);
    });
}
