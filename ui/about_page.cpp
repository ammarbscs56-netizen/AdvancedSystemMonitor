
#include "about_page.h"

#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QScrollArea>
#include <QDesktopServices>
#include <QProcess>
#include <QUrl>
#include <QStringList>

AboutPage::AboutPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void AboutPage::setupUi()
{
    setStyleSheet(R"(
        QWidget {
            background-color: #0b1220;
            color: #e8eef7;
            font-family: "Ubuntu";
        }

        QLabel#pageTitle {
            color: #ffffff;
            font-size: 31px;
            font-weight: 700;
        }

        QLabel#subtitle {
            color: #a6b6ca;
            font-size: 15px;
        }

        QFrame#aboutCard {
            background-color: #142235;
            border: 1px solid #293d55;
            border-radius: 11px;
        }

        QLabel#sectionTitle {
            color: #ffffff;
            font-size: 20px;
            font-weight: 700;
        }

        QLabel#bodyText {
            color: #b8c8da;
            font-size: 15px;
        }

        QLabel#featureDescription {
            color: #a6b6ca;
            font-size: 14px;
        }

        QLabel#developerName {
            color: #38bdf8;
            font-size: 17px;
            font-weight: 600;
        }

        QPushButton#githubButton {
            background-color: #087fe5;
            color: white;
            border: none;
            border-radius: 7px;
            padding: 12px 19px;
            font-size: 15px;
            font-weight: 600;
        }

        QPushButton#githubButton:hover {
            background-color: #079bea;
        }
    )");

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);

    auto *scrollContent = new QWidget;
    auto *mainLayout = new QVBoxLayout(scrollContent);

    mainLayout->setContentsMargins(30, 25, 30, 30);
    mainLayout->setSpacing(20);

    // Page heading
    auto *pageTitle = new QLabel("About");
    pageTitle->setObjectName("pageTitle");

    auto *subtitle = new QLabel(
        "Learn more about Advanced System Monitor."
    );
    subtitle->setObjectName("subtitle");

    mainLayout->addWidget(pageTitle);
    mainLayout->addWidget(subtitle);

    // Application identity
    auto *identityCard = new QFrame;
    identityCard->setObjectName("aboutCard");

    auto *identityLayout = new QVBoxLayout(identityCard);
    identityLayout->setContentsMargins(25, 28, 25, 28);
    identityLayout->setSpacing(14);

    auto *logo = new QLabel("▣");
    logo->setAlignment(Qt::AlignCenter);
    logo->setStyleSheet(
        "color: #08a9ff; font-size: 52px; font-weight: bold;"
    );

    auto *appName = new QLabel("Advanced System Monitor");
    appName->setAlignment(Qt::AlignCenter);
    appName->setStyleSheet(
        "color: #ffffff; font-size: 27px; font-weight: 700;"
    );

    auto *appDescription = new QLabel(
        "A Linux desktop application for real-time system monitoring."
    );
    appDescription->setObjectName("bodyText");
    appDescription->setAlignment(Qt::AlignCenter);
    appDescription->setWordWrap(true);

    auto *version = new QLabel("VERSION 1.0");
    version->setAlignment(Qt::AlignCenter);
    version->setStyleSheet(
        "color: #38bdf8; font-size: 13px; font-weight: 700;"
    );

    identityLayout->addWidget(logo);
    identityLayout->addWidget(appName);
    identityLayout->addWidget(appDescription);
    identityLayout->addWidget(version);

    mainLayout->addWidget(identityCard);

    // Project description
    auto *descriptionCard = new QFrame;
    descriptionCard->setObjectName("aboutCard");

    auto *descriptionLayout = new QVBoxLayout(descriptionCard);
    descriptionLayout->setContentsMargins(24, 22, 24, 22);
    descriptionLayout->setSpacing(14);

    auto *descriptionTitle = new QLabel("About the Project");
    descriptionTitle->setObjectName("sectionTitle");

    auto *descriptionText = new QLabel(
        "Advanced System Monitor is a C++ desktop application "
        "developed for Linux. It provides a centralized interface "
        "for observing system resource utilization, monitoring "
        "running processes, viewing storage information and "
        "checking operating system details.\n\n"
        "The project demonstrates operating system concepts "
        "including process monitoring, resource utilization "
        "and interaction with Linux system information."
    );

    descriptionText->setObjectName("bodyText");
    descriptionText->setWordWrap(true);

    descriptionLayout->addWidget(descriptionTitle);
    descriptionLayout->addWidget(descriptionText);

    mainLayout->addWidget(descriptionCard);

    // Features
    auto *featuresCard = new QFrame;
    featuresCard->setObjectName("aboutCard");

    auto *featuresLayout = new QVBoxLayout(featuresCard);
    featuresLayout->setContentsMargins(24, 22, 24, 22);
    featuresLayout->setSpacing(17);

    auto *featuresTitle = new QLabel("Key Features");
    featuresTitle->setObjectName("sectionTitle");

    featuresLayout->addWidget(featuresTitle);

    auto *featuresGrid = new QGridLayout;
    featuresGrid->setHorizontalSpacing(28);
    featuresGrid->setVerticalSpacing(20);

    const QStringList featureNames = {
        "CPU Monitoring",
        "Memory Monitoring",
        "Disk Monitoring",
        "Process Management",
        "Live Performance Charts",
        "System Information"
    };

    const QStringList featureDescriptions = {
        "Overall and individual CPU core utilization.",
        "RAM usage and available memory information.",
        "Disk capacity and filesystem utilization.",
        "View running processes and manage selected processes.",
        "Visualize CPU and memory usage history.",
        "View Linux, kernel and hardware information."
    };

    for (int i = 0; i < featureNames.size(); ++i) {
        auto *feature = new QWidget;
        auto *featureLayout = new QVBoxLayout(feature);

        featureLayout->setContentsMargins(0, 0, 0, 0);
        featureLayout->setSpacing(7);

        auto *featureTitle = new QLabel(
            "●  " + featureNames[i]
        );

        featureTitle->setStyleSheet(
            "color: #38bdf8; font-size: 16px; font-weight: 600;"
        );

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

    // Technology stack
    auto *technologyCard = new QFrame;
    technologyCard->setObjectName("aboutCard");

    auto *technologyLayout = new QVBoxLayout(technologyCard);
    technologyLayout->setContentsMargins(24, 22, 24, 22);
    technologyLayout->setSpacing(14);

    auto *technologyTitle = new QLabel("Technology Stack");
    technologyTitle->setObjectName("sectionTitle");

    auto *technologyText = new QLabel(
        "C++17  |  Qt 6  |  Qt Charts\n"
        "CMake  |  Ninja  |  Ubuntu Linux"
    );

    technologyText->setObjectName("bodyText");
    technologyText->setWordWrap(true);

    technologyLayout->addWidget(technologyTitle);
    technologyLayout->addWidget(technologyText);

    mainLayout->addWidget(technologyCard);

    // Team Members
    auto *teamCard = new QFrame;
    teamCard->setObjectName("aboutCard");

    auto *teamLayout = new QVBoxLayout(teamCard);
    teamLayout->setContentsMargins(24, 22, 24, 22);
    teamLayout->setSpacing(15);

    auto *teamTitle = new QLabel("Team Members");
    teamTitle->setObjectName("sectionTitle");

    teamLayout->addWidget(teamTitle);

    const QStringList teamMembers = {
        "Fatima Gulzar",
        "Faiza Ashraf",
        "Ammar Javed"
    };

    for (const QString &member : teamMembers) {
        auto *nameLabel = new QLabel("●  " + member);
        nameLabel->setObjectName("developerName");
        teamLayout->addWidget(nameLabel);
    }

    mainLayout->addWidget(teamCard);

    // GitHub repository
    auto *githubCard = new QFrame;
    githubCard->setObjectName("aboutCard");

    auto *githubLayout = new QVBoxLayout(githubCard);
    githubLayout->setContentsMargins(24, 22, 24, 22);
    githubLayout->setSpacing(14);

    auto *githubTitle = new QLabel("Project Repository");
    githubTitle->setObjectName("sectionTitle");

    auto *githubDescription = new QLabel(
        "Explore the source code and project development."
    );
    githubDescription->setObjectName("bodyText");
    githubDescription->setWordWrap(true);

    auto *githubButton = new QPushButton("Open GitHub Repository");
    githubButton->setObjectName("githubButton");
    githubButton->setCursor(Qt::PointingHandCursor);
    githubButton->setMaximumWidth(250);

    // Open GitHub through Windows browser in WSL2
    connect(githubButton, &QPushButton::clicked, this, []()
    {
        const QString repositoryUrl =
            "https://github.com/ammarbscs56-netizen/AdvancedSystemMonitor";

        bool opened = QProcess::startDetached(
            "explorer.exe",
            QStringList() << repositoryUrl
        );

        // Fallback for normal Linux desktop environments
        if (!opened) {
            QDesktopServices::openUrl(QUrl(repositoryUrl));
        }
    });

    githubLayout->addWidget(githubTitle);
    githubLayout->addWidget(githubDescription);
    githubLayout->addWidget(githubButton, 0, Qt::AlignLeft);

    mainLayout->addWidget(githubCard);

    // Footer
    auto *footer = new QLabel(
        "Advanced System Monitor  |  Version 1.0  |  C++17 and Qt 6"
    );

    footer->setAlignment(Qt::AlignCenter);
    footer->setStyleSheet(
        "color: #8293a8; font-size: 13px; padding: 14px;"
    );

    mainLayout->addWidget(footer);

    auto *scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setWidget(scrollContent);

    rootLayout->addWidget(scrollArea);
}
