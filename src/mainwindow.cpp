
#include "mainwindow.h"

#include "../ui/dashboard.h"
#include "../ui/process_page.h"
#include "../ui/performance_page.h"
#include "../ui/storage_page.h"
#include "../ui/system_info_page.h"
#include "../ui/about_page.h"

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QFrame>
#include <QList>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
    setupConnections();
}

void MainWindow::setupUi()
{
    setWindowTitle("Advanced System Monitor");
    resize(1440, 850);
    setMinimumSize(1100, 700);

    QWidget *central = new QWidget(this);
    central->setObjectName("centralWidget");

    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Sidebar
    QWidget *sidebar = new QWidget();
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(265);

    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(16, 25, 16, 18);
    sidebarLayout->setSpacing(10);

    QLabel *logo = new QLabel("▣");
    logo->setObjectName("logo");
    logo->setAlignment(Qt::AlignCenter);

    QLabel *appTitle = new QLabel(
        "Advanced\nSystem Monitor"
    );

    appTitle->setObjectName("appTitle");
    appTitle->setAlignment(Qt::AlignCenter);

    QLabel *appSubtitle = new QLabel("Linux System Monitor");
    appSubtitle->setObjectName("appSubtitle");
    appSubtitle->setAlignment(Qt::AlignCenter);

    sidebarLayout->addWidget(logo);
    sidebarLayout->addWidget(appTitle);
    sidebarLayout->addWidget(appSubtitle);
    sidebarLayout->addSpacing(25);

    // Navigation
    dashboardButton = new QPushButton("▦   Dashboard");
    performanceButton = new QPushButton("▥   Performance");
    processButton = new QPushButton("☷   Processes");
    storageButton = new QPushButton("▤   Storage");
    systemInfoButton = new QPushButton("ⓘ   System Information");
    aboutButton = new QPushButton("ⓘ   About");

    navigationButtons = {
        dashboardButton,
        performanceButton,
        processButton,
        storageButton,
        systemInfoButton,
        aboutButton
    };

    for (QPushButton *button : navigationButtons)
    {
        button->setObjectName("navigationButton");
        button->setMinimumHeight(49);
        button->setCursor(Qt::PointingHandCursor);
        button->setCheckable(true);

        sidebarLayout->addWidget(button);
    }

    sidebarLayout->addSpacing(18);

    QFrame *separator = new QFrame();
    separator->setFrameShape(QFrame::HLine);
    separator->setObjectName("sidebarSeparator");

    sidebarLayout->addWidget(separator);
    sidebarLayout->addStretch();

    QLabel *systemInfoLabel = new QLabel(
        "Linux System Monitor\n"
        "C++17  |  Qt 6"
    );

    systemInfoLabel->setObjectName("systemInfoFooter");
    systemInfoLabel->setAlignment(Qt::AlignCenter);
    systemInfoLabel->setMinimumHeight(85);

    sidebarLayout->addWidget(systemInfoLabel);

    // Pages
    pages = new QStackedWidget();
    pages->setObjectName("pageContainer");

    Dashboard *dashboard = new Dashboard();
    PerformancePage *performancePage = new PerformancePage();
    ProcessPage *processPage = new ProcessPage();
    StoragePage *storagePage = new StoragePage();
    SystemInfoPage *systemPage = new SystemInfoPage();
    AboutPage *aboutPage = new AboutPage();

    pages->addWidget(dashboard);          // Index 0
    pages->addWidget(performancePage);    // Index 1
    pages->addWidget(processPage);        // Index 2
    pages->addWidget(storagePage);        // Index 3
    pages->addWidget(systemPage);         // Index 4
    pages->addWidget(aboutPage);          // Index 5

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(pages, 1);

    setCentralWidget(central);

    // Original Theme
    setStyleSheet(R"(
        QMainWindow {
            background-color: #0b1220;
        }

        QWidget#centralWidget {
            background-color: #0b1220;
        }

        QWidget#sidebar {
            background-color: #0d1929;
            border-right: 1px solid #26374b;
        }

        QLabel {
            color: #e8eef7;
        }

        QLabel#logo {
            color: #08a9ff;
            font-size: 48px;
            font-weight: bold;
        }

        QLabel#appTitle {
            color: #ffffff;
            font-size: 23px;
            font-weight: bold;
        }

        QLabel#appSubtitle {
            color: #a6b6ca;
            font-size: 13px;
            padding-bottom: 8px;
        }

        QPushButton#navigationButton {
            color: #d7e1ee;
            background-color: transparent;
            border: none;
            border-radius: 9px;
            text-align: left;
            padding-left: 17px;
            font-size: 14px;
            font-weight: 600;
        }

        QPushButton#navigationButton:hover {
            background-color: #1b3047;
        }

        QPushButton#navigationButton:checked {
            color: white;
            background-color: #087fe5;
        }

        QFrame#sidebarSeparator {
            color: #26374b;
            background-color: #26374b;
            max-height: 1px;
        }

        QLabel#systemInfoFooter {
            background-color: #142438;
            border: 1px solid #26374b;
            border-radius: 10px;
            color: #b8c8da;
            font-size: 12px;
            padding: 10px;
        }

        QStackedWidget#pageContainer {
            background-color: #0b1220;
        }

        QGroupBox {
            color: #e8eef7;
            background-color: #142235;
            border: 1px solid #293d55;
            border-radius: 10px;
            margin-top: 15px;
            padding: 12px;
            font-weight: bold;
        }

        QProgressBar {
            background-color: #26374b;
            color: white;
            border: none;
            border-radius: 5px;
            text-align: center;
            min-height: 15px;
        }

        QProgressBar::chunk {
            background-color: #079bea;
            border-radius: 5px;
        }
    )");

    setActiveButton(dashboardButton);
    pages->setCurrentIndex(0);
}

void MainWindow::setupConnections()
{
    connect(dashboardButton, &QPushButton::clicked, this, [this]()
    {
        pages->setCurrentIndex(0);
        setActiveButton(dashboardButton);
    });

    connect(performanceButton, &QPushButton::clicked, this, [this]()
    {
        pages->setCurrentIndex(1);
        setActiveButton(performanceButton);
    });

    connect(processButton, &QPushButton::clicked, this, [this]()
    {
        pages->setCurrentIndex(2);
        setActiveButton(processButton);
    });

    connect(storageButton, &QPushButton::clicked, this, [this]()
    {
        pages->setCurrentIndex(3);
        setActiveButton(storageButton);
    });

    connect(systemInfoButton, &QPushButton::clicked, this, [this]()
    {
        pages->setCurrentIndex(4);
        setActiveButton(systemInfoButton);
    });

    connect(aboutButton, &QPushButton::clicked, this, [this]()
    {
        pages->setCurrentIndex(5);
        setActiveButton(aboutButton);
    });
}

void MainWindow::setActiveButton(QPushButton *activeButton)
{
    for (QPushButton *button : navigationButtons)
    {
        button->setChecked(button == activeButton);
    }
}
