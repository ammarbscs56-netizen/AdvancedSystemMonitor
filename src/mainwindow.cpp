<<<<<<< HEAD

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
#include <QSizePolicy>
#include <QFont>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
    setupConnections();
}

void MainWindow::setupUi()
{
    setWindowTitle("Advanced System Monitor");
    resize(1536, 950);
    setMinimumSize(1150, 750);

    QWidget *central = new QWidget(this);
    central->setObjectName("centralWidget");

    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // SIDEBAR
    sidebar = new QWidget(central);
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(235);

    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(19, 25, 19, 22);
    sidebarLayout->setSpacing(9);

    // Branding
    QHBoxLayout *brandLayout = new QHBoxLayout();
    brandLayout->setSpacing(12);

    QLabel *logo = new QLabel("ϟ");
    logo->setObjectName("logo");
    logo->setAlignment(Qt::AlignCenter);
    logo->setFixedSize(46, 46);

    QVBoxLayout *brandTextLayout = new QVBoxLayout();
    brandTextLayout->setSpacing(2);

    QLabel *appTitle = new QLabel("Advanced System");
    appTitle->setObjectName("appTitle");

    QLabel *appSubtitle = new QLabel("MONITOR");
    appSubtitle->setObjectName("appSubtitle");

    brandTextLayout->addWidget(appTitle);
    brandTextLayout->addWidget(appSubtitle);

    brandLayout->addWidget(logo);
    brandLayout->addLayout(brandTextLayout);
    brandLayout->addStretch();

    sidebarLayout->addLayout(brandLayout);
    sidebarLayout->addSpacing(42);

    QLabel *workspaceLabel = new QLabel("WORKSPACE");
    workspaceLabel->setObjectName("navigationHeading");
    sidebarLayout->addWidget(workspaceLabel);
    sidebarLayout->addSpacing(8);

    // Navigation
    dashboardButton = new QPushButton("▦    Monitoring");
    performanceButton = new QPushButton("▥    Performance");
    processButton = new QPushButton("☷    Processes");
    storageButton = new QPushButton("▣    Storage");
    systemInfoButton = new QPushButton("ⓘ    System Info");
    aboutButton = new QPushButton("⚙    About");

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
        button->setMinimumHeight(48);
        button->setCursor(Qt::PointingHandCursor);
        button->setCheckable(true);
        button->setFocusPolicy(Qt::NoFocus);
        button->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Fixed
        );

        sidebarLayout->addWidget(button);
    }

    sidebarLayout->addStretch();

    // Sidebar footer
    QFrame *separator = new QFrame();
    separator->setObjectName("sidebarSeparator");
    separator->setFrameShape(QFrame::HLine);

    sidebarLayout->addWidget(separator);
    sidebarLayout->addSpacing(15);

    QLabel *footerTitle = new QLabel("SYSTEM MONITOR");
    footerTitle->setObjectName("footerTitle");

    QLabel *footerSubtitle = new QLabel(
        "Linux Desktop Application\nC++17  |  Qt 6"
    );
    footerSubtitle->setObjectName("footerSubtitle");

    sidebarLayout->addWidget(footerTitle);
    sidebarLayout->addWidget(footerSubtitle);

    // MAIN CONTENT
    QWidget *content = new QWidget(central);
    content->setObjectName("mainContent");

    QVBoxLayout *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(28, 22, 28, 20);
    contentLayout->setSpacing(18);

    // Page header
    QHBoxLayout *headerLayout = new QHBoxLayout();

    QVBoxLayout *headerTextLayout = new QVBoxLayout();
    headerTextLayout->setSpacing(4);

    pageTitle = new QLabel("Monitoring Dashboard");
    pageTitle->setObjectName("pageTitle");

    pageSubtitle = new QLabel("Real-time system overview");
    pageSubtitle->setObjectName("pageSubtitle");

    headerTextLayout->addWidget(pageTitle);
    headerTextLayout->addWidget(pageSubtitle);

    headerLayout->addLayout(headerTextLayout);
    headerLayout->addStretch();

    contentLayout->addLayout(headerLayout);

    // Pages
    pages = new QStackedWidget(content);
    pages->setObjectName("pageContainer");

    pages->addWidget(new Dashboard());
    pages->addWidget(new PerformancePage());
    pages->addWidget(new ProcessPage());
    pages->addWidget(new StoragePage());
    pages->addWidget(new SystemInfoPage());
    pages->addWidget(new AboutPage());

    contentLayout->addWidget(pages, 1);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(content, 1);

    setCentralWidget(central);

    // GLOBAL THEME
    setStyleSheet(R"(
        QMainWindow,
        QWidget#centralWidget,
        QWidget#mainContent {
            background-color: #090b10;
        }

        QWidget#sidebar {
            background-color: #0d1018;
            border-right: 1px solid #252a36;
        }

        QLabel {
            color: #e8eaf0;
            background: transparent;
        }

        QLabel#logo {
            color: #00e6a0;
            background-color: #142c29;
            border: 1px solid #205b4c;
            border-radius: 12px;
            font-size: 31px;
            font-weight: bold;
        }

        QLabel#appTitle {
            color: #ffffff;
            font-size: 15px;
            font-weight: bold;
        }

        QLabel#appSubtitle {
            color: #00dba0;
            font-size: 10px;
            font-weight: bold;
            letter-spacing: 2px;
        }

        QLabel#navigationHeading {
            color: #737d91;
            font-size: 10px;
            font-weight: bold;
            letter-spacing: 2px;
            padding-left: 10px;
        }

        QPushButton#navigationButton {
            color: #aab2c2;
            background-color: transparent;
            border: 1px solid transparent;
            border-radius: 9px;
            text-align: left;
            padding-left: 14px;
            font-size: 13px;
            font-weight: 500;
        }

        QPushButton#navigationButton:hover {
            color: #ffffff;
            background-color: #191e29;
            border: 1px solid #292f3d;
        }

        QPushButton#navigationButton:checked {
            color: #ffffff;
            background-color: #211c3c;
            border: 1px solid #7052d8;
            font-weight: bold;
        }

        QLabel#pageTitle {
            color: #f4f5fa;
            font-size: 23px;
            font-weight: bold;
        }

        QLabel#pageSubtitle {
            color: #818b9d;
            font-size: 12px;
        }

        QFrame#sidebarSeparator {
            background-color: #252a36;
            border: none;
            max-height: 1px;
        }

        QLabel#footerTitle {
            color: #9aa3b4;
            font-size: 10px;
            font-weight: bold;
            letter-spacing: 1px;
        }

        QLabel#footerSubtitle {
            color: #737d91;
            font-size: 11px;
        }

        QStackedWidget#pageContainer {
            background-color: transparent;
            border: none;
        }

        QToolTip {
            background-color: #202633;
            color: white;
            border: 1px solid #454d60;
            padding: 6px;
            border-radius: 5px;
        }

        QScrollBar:vertical {
            background-color: #10141d;
            width: 8px;
            border: none;
        }

        QScrollBar::handle:vertical {
            background-color: #424b5c;
            border-radius: 4px;
            min-height: 25px;
        }

        QScrollBar::handle:vertical:hover {
            background-color: #657187;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0;
        }

        QScrollBar:horizontal {
            background-color: #10141d;
            height: 8px;
            border: none;
        }

        QScrollBar::handle:horizontal {
            background-color: #424b5c;
            border-radius: 4px;
            min-width: 25px;
        }

        QScrollBar::add-line:horizontal,
        QScrollBar::sub-line:horizontal {
            width: 0;
        }
    )");

    setActiveButton(dashboardButton);
    pages->setCurrentIndex(0);
    updatePageHeader(0);
}

// NAVIGATION
void MainWindow::setupConnections()
{
    const QList<QPushButton *> buttons = navigationButtons;

    for (int i = 0; i < buttons.size(); ++i)
    {
        connect(buttons[i], &QPushButton::clicked,
                this, [this, i, buttons]()
        {
            pages->setCurrentIndex(i);
            setActiveButton(buttons[i]);
            updatePageHeader(i);
        });
    }
}

void MainWindow::setActiveButton(QPushButton *activeButton)
{
    for (QPushButton *button : navigationButtons)
    {
        button->setChecked(button == activeButton);
    }
}

void MainWindow::updatePageHeader(int index)
{
    const QStringList titles = {
        "Monitoring Dashboard",
        "System Performance",
        "Running Processes",
        "Storage Overview",
        "System Information",
        "About Application"
    };

    const QStringList subtitles = {
        "Real-time system overview",
        "CPU and memory performance metrics",
        "Monitor and manage running processes",
        "Disk usage and storage information",
        "Hardware and operating system details",
        "Application information and technologies"
    };

    if (index >= 0 && index < titles.size())
    {
        pageTitle->setText(titles[index]);
        pageSubtitle->setText(subtitles[index]);
    }
}
=======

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
>>>>>>> d740603 (Updated Advanced System Monitor)
