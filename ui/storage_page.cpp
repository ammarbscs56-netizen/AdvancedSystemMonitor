
#include "storage_page.h"
#include "../monitors/disk_monitor.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QProgressBar>
#include <QTimer>
#include <QFrame>
#include <QFileInfo>
#include <QDir>
#include <QString>

StoragePage::StoragePage(QWidget *parent)
    : QWidget(parent),
      diskMonitor(new DiskMonitor("/")),
      refreshTimer(new QTimer(this))
{
    setupUi();

    refreshStorage();

    connect(refreshTimer, &QTimer::timeout,
            this, &StoragePage::refreshStorage);

    refreshTimer->start(2000);
}

QString StoragePage::formatBytes(std::uint64_t bytes) const
{
    const double gb = static_cast<double>(bytes) / (1024.0 * 1024.0 * 1024.0);

    if (gb >= 1024.0) {
        return QString::number(gb / 1024.0, 'f', 2) + " TB";
    }

    return QString::number(gb, 'f', 2) + " GB";
}

void StoragePage::setupUi()
{
    setStyleSheet(R"(
        QWidget {
            background-color: #0B1120;
            color: #E5E7EB;
            font-family: "Ubuntu";
        }

        QLabel#pageTitle {
            font-size: 26px;
            font-weight: 700;
            color: #F8FAFC;
        }

        QLabel#subtitle {
            color: #94A3B8;
            font-size: 13px;
        }

        QFrame#storageCard {
            background-color: #151F32;
            border: 1px solid #26354D;
            border-radius: 12px;
        }

        QLabel.cardTitle {
            color: #94A3B8;
            font-size: 13px;
        }

        QLabel.cardValue {
            color: #F8FAFC;
            font-size: 25px;
            font-weight: 700;
        }

        QProgressBar {
            background-color: #26354D;
            border: none;
            border-radius: 6px;
            height: 12px;
            text-align: center;
        }

        QProgressBar::chunk {
            background-color: #38BDF8;
            border-radius: 6px;
        }
    )");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 28, 30, 28);
    mainLayout->setSpacing(22);

    auto *title = new QLabel("Storage");
    title->setObjectName("pageTitle");

    auto *subtitle = new QLabel(
        "Monitor disk capacity, used space and available storage."
    );
    subtitle->setObjectName("subtitle");

    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    auto createCard = [](const QString &heading,
                         QLabel **valueLabel) -> QFrame *
    {
        auto *card = new QFrame;
        card->setObjectName("storageCard");

        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(22, 20, 22, 20);
        layout->setSpacing(12);

        auto *headingLabel = new QLabel(heading);
        headingLabel->setProperty("class", "cardTitle");
        headingLabel->setStyleSheet("color: #94A3B8; font-size: 13px;");

        *valueLabel = new QLabel("--");
        (*valueLabel)->setProperty("class", "cardValue");
        (*valueLabel)->setStyleSheet(
            "color: #F8FAFC; font-size: 25px; font-weight: 700;"
        );

        layout->addWidget(headingLabel);
        layout->addWidget(*valueLabel);
        layout->addStretch();

        return card;
    };

    auto *cardsLayout = new QGridLayout;
    cardsLayout->setSpacing(16);

    cardsLayout->addWidget(
        createCard("TOTAL CAPACITY", &totalValue), 0, 0
    );

    cardsLayout->addWidget(
        createCard("USED SPACE", &usedValue), 0, 1
    );

    cardsLayout->addWidget(
        createCard("AVAILABLE SPACE", &availableValue), 1, 0
    );

    cardsLayout->addWidget(
        createCard("STORAGE USAGE", &usageValue), 1, 1
    );

    mainLayout->addLayout(cardsLayout);

    auto *usageCard = new QFrame;
    usageCard->setObjectName("storageCard");

    auto *usageLayout = new QVBoxLayout(usageCard);
    usageLayout->setContentsMargins(22, 22, 22, 22);
    usageLayout->setSpacing(15);

    auto *usageHeading = new QLabel("Disk Usage");
    usageHeading->setStyleSheet(
        "font-size: 17px; font-weight: 600; color: #F8FAFC;"
    );

    auto *usageDescription = new QLabel(
        "Current storage utilization of the root filesystem."
    );
    usageDescription->setStyleSheet("color: #94A3B8;");

    usageBar = new QProgressBar;
    usageBar->setRange(0, 100);
    usageBar->setValue(0);
    usageBar->setTextVisible(false);

    usageLayout->addWidget(usageHeading);
    usageLayout->addWidget(usageDescription);
    usageLayout->addWidget(usageBar);

    mainLayout->addWidget(usageCard);

    auto *detailsCard = new QFrame;
    detailsCard->setObjectName("storageCard");

    auto *detailsLayout = new QVBoxLayout(detailsCard);
    detailsLayout->setContentsMargins(22, 22, 22, 22);
    detailsLayout->setSpacing(16);

    auto *detailsHeading = new QLabel("Filesystem Information");
    detailsHeading->setStyleSheet(
        "font-size: 17px; font-weight: 600; color: #F8FAFC;"
    );

    auto *detailsGrid = new QGridLayout;
    detailsGrid->setHorizontalSpacing(30);
    detailsGrid->setVerticalSpacing(14);

    auto addDetail = [&](int row, const QString &name, QLabel **value)
    {
        auto *nameLabel = new QLabel(name);
        nameLabel->setStyleSheet("color: #94A3B8;");

        *value = new QLabel("--");
        (*value)->setStyleSheet(
            "color: #E2E8F0; font-weight: 600;"
        );

        detailsGrid->addWidget(nameLabel, row, 0);
        detailsGrid->addWidget(*value, row, 1);
    };

    addDetail(0, "Mount point", &mountValue);
    addDetail(1, "Filesystem", &filesystemValue);

    detailsLayout->addWidget(detailsHeading);
    detailsLayout->addLayout(detailsGrid);

    mainLayout->addWidget(detailsCard);
    mainLayout->addStretch();
}

void StoragePage::refreshStorage()
{
    diskMonitor->update();

    const std::uint64_t total = diskMonitor->getTotalSpace();
    const std::uint64_t used = diskMonitor->getUsedSpace();
    const std::uint64_t available = diskMonitor->getAvailableSpace();

    const double percentage = diskMonitor->getUsagePercentage();

    totalValue->setText(formatBytes(total));
    usedValue->setText(formatBytes(used));
    availableValue->setText(formatBytes(available));

    usageValue->setText(
        QString::number(percentage, 'f', 1) + "%"
    );

    usageBar->setValue(
        qBound(0, static_cast<int>(percentage), 100)
    );

    mountValue->setText("/");

    QFileInfo rootInfo("/");
    filesystemValue->setText(
        rootInfo.exists() ? "Root filesystem" : "Unavailable"
    );
}
