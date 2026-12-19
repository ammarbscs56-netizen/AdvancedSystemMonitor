#include "about_page.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QScrollArea>
#include <QDesktopServices>
#include <QUrl>
#include <QStringList>
#include <QSizePolicy>

// --------------------------------------------------
// CONSTRUCTOR
// --------------------------------------------------

AboutPage::AboutPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

// --------------------------------------------------
// MAIN UI
// --------------------------------------------------

void AboutPage::setupUi()
{
    setObjectName("aboutPage");

    setStyleSheet(R"(
        QWidget#aboutPage {
            background-color: #080b11;
            color: #edf2fa;
            font-family: "Ubuntu", "Arial";
        }

        QLabel#pageTitle {
            color: #f5f7fb;
            font-size: 27px;
            font-weight: bold;
        }

        QLabel#subtitle {
            color: #8995a8;
            font-size: 12px;
        }

        QFrame#aboutCard {
            background-color: #111722;
            border: 1px solid #293448;
            border-radius: 12px;
        }

        QLabel#sectionTitle {
            color: #f2f5fa;
            font-size: 16px;
            font-weight: bold;
        }

        QLabel#bodyText {
            color: #aab6c8;
            font-size: 12px;
        }

        QLabel#featureTitle {
            color: #45c8e5;
            font-size: 13px;
            font-weight: bold;
        }

        QLabel#featureDescription {
            color: #929fb2;
            font-size: 11px;
        }

        QLabel#developerName {
            color: #e5edf8;
            font-size: 13px;
            font-weight: 600;
        }

        QLabel#technologyTag {
            background-color: #1b2637;
            color: #66cce7;
            border: 1px solid #30445b;
            border-radius: 7px;
            padding: 9px 14px;
            font-size: 12px;
            font-weight: 600;
        }

        QLabel#versionTag {
            background-color: #12352f;
            color: #36d9a5;
            border: 1px solid #1e6654;
            border-radius: 8px;
            padding: 7px 13px;
            font-size: 11px;
            font-weight: bold;
        }

        QPushButton#githubButton {
            background-color: #176c91;
            color: white;
            border: 1px solid #2789b3;
            border-radius: 8px;
            padding: 11px 18px;
            font-size: 12px;
            font-weight: bold;
        }

        QPushButton#githubButton:hover {
            background-color: #2186ad;
        }

        QScrollArea {
            background-color: #080b11;
            border: none;
        }

        QScrollArea > QWidget > QWidget {
            background-color: #080b11;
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

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0;
        }
    )");

    // ------------------------------------------------
    // ROOT AND SCROLL AREA
    // ------------------------------------------------

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);

    auto *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    auto *content = new QWidget();
    content->setObjectName("aboutContent");

    content->setStyleSheet(
        "QWidget#aboutContent {"
        " background-color: #080b11;"
        " color: #edf2fa;"
        "}"
    );

    auto *mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(24, 22, 24, 25);
    mainLayout->setSpacing(15);

    // ------------------------------------------------
    // PAGE HEADER
    // ------------------------------------------------

    auto *headerLayout = new QHBoxLayout();

    auto *headingLayout = new QVBoxLayout();
    headingLayout->setSpacing(4);

    auto *pageTitle = new QLabel("About");
    pageTitle->setObjectName("pageTitle");

    auto *subtitle = new QLabel(
        "Application information, technologies and project details."
    );
    subtitle->setObjectName("subtitle");

    headingLayout->addWidget(pageTitle);
    headingLayout->addWidget(subtitle);

    auto *versionTag = new QLabel("VERSION 1.0");
    versionTag->setObjectName("versionTag");
    versionTag->setAlignment(Qt::AlignCenter);

    headerLayout->addLayout(headingLayout);
    headerLayout->addStretch();
    headerLayout->addWidget(versionTag, 0, Qt::AlignTop);

    mainLayout->addLayout(headerLayout);

    // ------------------------------------------------
    // APPLICATION HERO CARD
    // ------------------------------------------------

    auto *heroCard = new QFrame();
    heroCard->setObjectName("aboutCard");

    auto *heroLayout = new QHBoxLayout(heroCard);
    heroLayout->setContentsMargins(24, 24, 24, 24);
    heroLayout->setSpacing(22);

    auto *logo = new QLabel("ϟ");
    logo->setAlignment(Qt::AlignCenter);
    logo->setFixedSize(78, 78);

    logo->setStyleSheet(R"(
        QLabel {
            background-color: #12352f;
            color: #00dfa5;
            border: 1px solid #24745d;
            border-radius: 18px;
            font-size: 49px;
            font-weight: bold;
        }
    )");

    auto *heroTextLayout = new QVBoxLayout();
    heroTextLayout->setSpacing(7);

    auto *appName = new QLabel("Advanced System Monitor");

    appName->setStyleSheet(
        "font-size: 22px;"
        "font-weight: bold;"
        "color: #ffffff;"
    );

    auto *appDescription = new QLabel(
        "A Linux desktop application for real-time system monitoring."
    );

    appDescription->setObjectName("bodyText");
    appDescription->setWordWrap(true);

    auto *appDetails = new QLabel(
        "Monitor system resources, inspect running processes and "
        "view hardware and operating system information."
    );

    appDetails->setObjectName("bodyText");
    appDetails->setWordWrap(true);

    heroTextLayout->addWidget(appName);
    heroTextLayout->addWidget(appDescription);
    heroTextLayout->addWidget(appDetails);
    heroTextLayout->addStretch();

    heroLayout->addWidget(logo);
    heroLayout->addLayout(heroTextLayout, 1);

    mainLayout->addWidget(heroCard);

    // ------------------------------------------------
    // PROJECT OVERVIEW
    // ------------------------------------------------

    auto *overviewCard = new QFrame();
    overviewCard->setObjectName("aboutCard");

    auto *overviewLayout = new QVBoxLayout(overviewCard);
    overviewLayout->setContentsMargins(20, 18, 20, 18);
    overviewLayout->setSpacing(10);

    auto *overviewTitle = new QLabel("Project Overview");
    overviewTitle->setObjectName("sectionTitle");

    auto *overviewText = new QLabel(
        "Advanced System Monitor is a C++ desktop application developed "
        "for Linux. It provides a centralized interface for observing "
        "CPU utilization, memory usage, disk capacity and running "
        "processes.\n\n"
        "The project demonstrates operating system concepts such as "
        "process monitoring, resource management and accessing system "
        "information through the Linux /proc filesystem."
    );

    overviewText->setObjectName("bodyText");
    overviewText->setWordWrap(true);

    overviewLayout->addWidget(overviewTitle);
    overviewLayout->addWidget(overviewText);

    mainLayout->addWidget(overviewCard);

    // ------------------------------------------------
    // KEY FEATURES
    // ------------------------------------------------

    auto *featuresCard = new QFrame();
    featuresCard->setObjectName("aboutCard");

    auto *featuresLayout = new QVBoxLayout(featuresCard);
    featuresLayout->setContentsMargins(20, 18, 20, 18);
    featuresLayout->setSpacing(14);

    auto *featuresTitle = new QLabel("Key Features");
    featuresTitle->setObjectName("sectionTitle");

    featuresLayout->addWidget(featuresTitle);

    auto *featuresGrid = new QGridLayout();
    featuresGrid->setHorizontalSpacing(25);
    featuresGrid->setVerticalSpacing(17);

    const QStringList featureNames = {
        "CPU Monitoring",
        "Memory Monitoring",
        "Disk Monitoring",
        "Process Management",
        "Performance Charts",
        "System Information"
    };

    const QStringList featureDescriptions = {
        "Monitor overall CPU and individual core utilization.",
        "View RAM usage, available memory and memory statistics.",
        "Inspect disk capacity and filesystem utilization.",
        "View, search and manage running Linux processes.",
        "Visualize live CPU, RAM and swap usage history.",
        "Inspect operating system, kernel and hardware details."
    };

    for (int i = 0; i < featureNames.size(); ++i)
    {
        auto *feature = new QWidget();

        auto *featureLayout = new QVBoxLayout(feature);
        featureLayout->setContentsMargins(0, 0, 0, 0);
        featureLayout->setSpacing(5);

        auto *featureTitle = new QLabel(
            "●  " + featureNames[i]
        );

        featureTitle->setObjectName("featureTitle");

        auto *featureDescription = new QLabel(
            featureDescriptions[i]
        );

        featureDescription->setObjectName("featureDescription");
        featureDescription->setWordWrap(true);

        featureLayout->addWidget(featureTitle);
        featureLayout->addWidget(featureDescription);

        featuresGrid->addWidget(feature, i / 2, i % 2);
    }

    featuresLayout->addLayout(featuresGrid);

    mainLayout->addWidget(featuresCard);

    // ------------------------------------------------
    // TECHNOLOGY STACK
    // ------------------------------------------------

    auto *technologyCard = new QFrame();
    technologyCard->setObjectName("aboutCard");

    auto *technologyLayout = new QVBoxLayout(technologyCard);
    technologyLayout->setContentsMargins(20, 18, 20, 18);
    technologyLayout->setSpacing(13);

    auto *technologyTitle = new QLabel("Technology Stack");
    technologyTitle->setObjectName("sectionTitle");

    technologyLayout->addWidget(technologyTitle);

    auto *technologyGrid = new QGridLayout();
    technologyGrid->setHorizontalSpacing(10);
    technologyGrid->setVerticalSpacing(10);

    const QStringList technologies = {
        "C++17",
        "Qt 6",
        "Qt Charts",
        "CMake",
        "Ninja",
        "Ubuntu Linux"
    };

    for (int i = 0; i < technologies.size(); ++i)
    {
        auto *tag = new QLabel(technologies[i]);

        tag->setObjectName("technologyTag");
        tag->setAlignment(Qt::AlignCenter);

        technologyGrid->addWidget(tag, i / 3, i % 3);
    }

    technologyLayout->addLayout(technologyGrid);

    mainLayout->addWidget(technologyCard);

    // ------------------------------------------------
    // TEAM MEMBERS
    // ------------------------------------------------

    auto *teamCard = new QFrame();
    teamCard->setObjectName("aboutCard");

    auto *teamLayout = new QVBoxLayout(teamCard);
    teamLayout->setContentsMargins(20, 18, 20, 18);
    teamLayout->setSpacing(12);

    auto *teamTitle = new QLabel("Team Members");
    teamTitle->setObjectName("sectionTitle");

    auto *teamDescription = new QLabel(
        "People involved in the project."
    );

    teamDescription->setObjectName("bodyText");

    teamLayout->addWidget(teamTitle);
    teamLayout->addWidget(teamDescription);

    const QStringList teamMembers = {
        "Fatima",
        "Faiza Ashraf",
        "Ammar Javed"
    };

    auto *membersLayout = new QGridLayout();
    membersLayout->setHorizontalSpacing(12);
    membersLayout->setVerticalSpacing(10);

    for (int i = 0; i < teamMembers.size(); ++i)
    {
        auto *memberCard = new QFrame();

        memberCard->setStyleSheet(R"(
            QFrame {
                background-color: #192333;
                border: 1px solid #2b3a50;
                border-radius: 8px;
            }
        )");

        auto *memberLayout = new QHBoxLayout(memberCard);
        memberLayout->setContentsMargins(12, 10, 12, 10);
        memberLayout->setSpacing(10);

        auto *memberIcon = new QLabel("●");

        memberIcon->setStyleSheet(
            "color: #39c8e5; font-size: 13px;"
        );

        auto *memberName = new QLabel(teamMembers[i]);
        memberName->setObjectName("developerName");

        memberLayout->addWidget(memberIcon);
        memberLayout->addWidget(memberName);
        memberLayout->addStretch();

        membersLayout->addWidget(memberCard, i, 0);
    }

    teamLayout->addLayout(membersLayout);

    mainLayout->addWidget(teamCard);

    // ------------------------------------------------
    // GITHUB REPOSITORY
    // ------------------------------------------------

    auto *repositoryCard = new QFrame();
    repositoryCard->setObjectName("aboutCard");

    auto *repositoryLayout = new QHBoxLayout(repositoryCard);
    repositoryLayout->setContentsMargins(20, 18, 20, 18);
    repositoryLayout->setSpacing(15);

    auto *repositoryTextLayout = new QVBoxLayout();
    repositoryTextLayout->setSpacing(6);

    auto *repositoryTitle = new QLabel("Project Repository");
    repositoryTitle->setObjectName("sectionTitle");

    auto *repositoryDescription = new QLabel(
        "Explore the source code and project development on GitHub."
    );

    repositoryDescription->setObjectName("bodyText");
    repositoryDescription->setWordWrap(true);

    repositoryTextLayout->addWidget(repositoryTitle);
    repositoryTextLayout->addWidget(repositoryDescription);

    auto *githubButton = new QPushButton(
        "Open GitHub Repository"
    );

    githubButton->setObjectName("githubButton");
    githubButton->setCursor(Qt::PointingHandCursor);
    githubButton->setMinimumWidth(190);

    const QString repositoryUrl =
        "https://github.com/ammarbscs56-netizen/AdvancedSystemMonitor";

    connect(
        githubButton,
        &QPushButton::clicked,
        this,
        [repositoryUrl]()
        {
            QDesktopServices::openUrl(QUrl(repositoryUrl));
        }
    );

    repositoryLayout->addLayout(repositoryTextLayout, 1);
    repositoryLayout->addWidget(githubButton);

    mainLayout->addWidget(repositoryCard);

    // ------------------------------------------------
    // FOOTER
    // ------------------------------------------------

    auto *footer = new QLabel(
        "Advanced System Monitor  |  Version 1.0  |  Built with C++17 and Qt 6"
    );

    footer->setAlignment(Qt::AlignCenter);

    footer->setStyleSheet(
        "color: #77869b;"
        "font-size: 10px;"
        "padding: 10px;"
    );

    mainLayout->addWidget(footer);

    mainLayout->addStretch();

    // ------------------------------------------------
    // SCROLL AREA
    // ------------------------------------------------

    scrollArea->setWidget(content);
    rootLayout->addWidget(scrollArea);
}