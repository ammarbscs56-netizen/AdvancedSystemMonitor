
#include "storage_page.h"
#include "../monitors/disk_monitor.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QProgressBar>
#include <QTimer>
#include <QFrame>
#include <QPainter>
#include <QPaintEvent>
#include <QPen>
#include <QColor>
#include <QFont>
#include <QSizePolicy>
#include <QPainterPath>
#include <QLinearGradient>
#include <QDateTime>
#include <QFileInfo>
#include <QStorageInfo>
#include <QtGlobal>

#include <algorithm>

// --------------------------------------------------
// CUSTOM STORAGE DONUT
// --------------------------------------------------

class StorageDonutWidget : public QWidget
{
public:
    explicit StorageDonutWidget(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setMinimumSize(190, 190);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }

    void setPercentage(double percentage)
    {
        usagePercentage = qBound(0.0, percentage, 100.0);
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        const int side = qMin(width(), height());

        QRectF ringRect(
            (width() - side * 0.78) / 2.0,
            (height() - side * 0.78) / 2.0,
            side * 0.78,
            side * 0.78
        );

        const qreal ringWidth = side * 0.105;

        // Background ring
        QPen backgroundPen(
            QColor("#253b36"),
            ringWidth,
            Qt::SolidLine,
            Qt::RoundCap
        );

        painter.setPen(backgroundPen);
        painter.setBrush(Qt::NoBrush);

        painter.drawArc(
            ringRect,
            90 * 16,
            -360 * 16
        );

        // Used space ring
        if (usagePercentage > 0.0)
        {
            QPen usagePen(
                QColor("#9bf36b"),
                ringWidth,
                Qt::SolidLine,
                Qt::RoundCap
            );

            painter.setPen(usagePen);

            painter.drawArc(
                ringRect,
                90 * 16,
                -static_cast<int>(usagePercentage * 3.6 * 16)
            );
        }

        // Center background
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#101b18"));

        const qreal centerSize = side * 0.48;

        QRectF centerRect(
            (width() - centerSize) / 2.0,
            (height() - centerSize) / 2.0,
            centerSize,
            centerSize
        );

        painter.drawEllipse(centerRect);

        // Percentage text
        painter.setPen(QColor("#ffffff"));

        QFont valueFont("Ubuntu", 23, QFont::Bold);
        painter.setFont(valueFont);

        painter.drawText(
            centerRect.adjusted(0, -8, 0, -8),
            Qt::AlignCenter,
            QString::number(usagePercentage, 'f', 1) + "%"
        );

        QFont captionFont("Ubuntu", 9);
        painter.setFont(captionFont);
        painter.setPen(QColor("#9caea6"));

        painter.drawText(
            centerRect.adjusted(0, 28, 0, 28),
            Qt::AlignCenter,
            "USED SPACE"
        );
    }

private:
    double usagePercentage = 0.0;
};

// --------------------------------------------------
// CONSTRUCTOR
// --------------------------------------------------

StoragePage::StoragePage(QWidget *parent)
    : QWidget(parent),
      diskMonitor(new DiskMonitor("/")),
      refreshTimer(new QTimer(this))
{
    setupUi();
    setupConnections();

    refreshStorage();

    refreshTimer->start(2000);
}

// --------------------------------------------------
// DESTRUCTOR
// --------------------------------------------------

StoragePage::~StoragePage()
{
    delete diskMonitor;
    diskMonitor = nullptr;
}

// --------------------------------------------------
// FORMAT BYTES
// --------------------------------------------------

QString StoragePage::formatBytes(std::uint64_t bytes) const
{
    constexpr double KB = 1024.0;
    constexpr double MB = KB * 1024.0;
    constexpr double GB = MB * 1024.0;
    constexpr double TB = GB * 1024.0;

    const double value = static_cast<double>(bytes);

    if (value >= TB)
        return QString::number(value / TB, 'f', 2) + " TB";

    if (value >= GB)
        return QString::number(value / GB, 'f', 2) + " GB";

    if (value >= MB)
        return QString::number(value / MB, 'f', 2) + " MB";

    if (value >= KB)
        return QString::number(value / KB, 'f', 2) + " KB";

    return QString::number(bytes) + " Bytes";
}

// --------------------------------------------------
// SETUP UI
// --------------------------------------------------

void StoragePage::setupUi()
{
    setObjectName("storagePage");

    setStyleSheet(R"(
        QWidget#storagePage {
            background-color: #101b18;
            color: #f2f7f2;
            font-family: "Ubuntu", "Arial";
        }

        QFrame#storageCard {
            background-color: #050907;
            border: 1px solid #263b32;
            border-radius: 17px;
        }

        QLabel#pageTitle {
            color: #f5fff5;
            font-size: 27px;
            font-weight: bold;
        }

        QLabel#pageSubtitle {
            color: #9aafa2;
            font-size: 12px;
        }

        QLabel#sectionTitle {
            color: #f4fff5;
            font-size: 17px;
            font-weight: bold;
        }

        QLabel#cardTitle {
            color: #a3b7aa;
            font-size: 12px;
            font-weight: 600;
        }

        QLabel#cardValue {
            color: #ffffff;
            font-size: 25px;
            font-weight: bold;
        }

        QLabel#smallValue {
            color: #d7e6dc;
            font-size: 12px;
            font-weight: 600;
        }

        QLabel#mutedText {
            color: #84998d;
            font-size: 11px;
        }

        QLabel#greenText {
            color: #a3f477;
            font-size: 12px;
            font-weight: bold;
        }

        QProgressBar {
            background-color: #252b28;
            border: none;
            border-radius: 7px;
            min-height: 14px;
            max-height: 14px;
            text-align: center;
        }

        QProgressBar::chunk {
            border-radius: 7px;
            background-color: #9bf36b;
        }

        QProgressBar#availableBar::chunk {
            background-color: #43cbd7;
        }

        QFrame#totalCard {
            background-color: #075e49;
            border: 1px solid #159b72;
            border-radius: 18px;
        }

        QLabel#totalCardTitle {
            color: #d8ffeb;
            font-size: 14px;
            font-weight: 600;
        }

        QLabel#totalCardValue {
            color: #ffffff;
            font-size: 34px;
            font-weight: bold;
        }

        QFrame#detailSeparator {
            background-color: #293a32;
            border: none;
            max-height: 1px;
        }
    )");

    // Main layout
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 22, 25, 22);
    mainLayout->setSpacing(17);

    // ------------------------------------------------
    // PAGE HEADER
    // ------------------------------------------------

    auto *headerLayout = new QHBoxLayout();

    auto *headingLayout = new QVBoxLayout();
    headingLayout->setSpacing(5);

    auto *title = new QLabel("Storage Overview");
    title->setObjectName("pageTitle");

    auto *subtitle = new QLabel(
        "Monitor disk capacity, utilization and available space"
    );
    subtitle->setObjectName("pageSubtitle");

    headingLayout->addWidget(title);
    headingLayout->addWidget(subtitle);

    auto *liveLabel = new QLabel("●  LIVE MONITORING");
    liveLabel->setObjectName("greenText");

    headerLayout->addLayout(headingLayout);
    headerLayout->addStretch();
    headerLayout->addWidget(liveLabel);

    mainLayout->addLayout(headerLayout);

    // ------------------------------------------------
    // TOTAL STORAGE CARD
    // ------------------------------------------------

    auto *totalCard = new QFrame();
    totalCard->setObjectName("totalCard");
    totalCard->setMinimumHeight(115);

    auto *totalLayout = new QVBoxLayout(totalCard);
    totalLayout->setContentsMargins(22, 17, 22, 17);
    totalLayout->setSpacing(7);

    auto *totalHeading = new QLabel("TOTAL STORAGE");
    totalHeading->setObjectName("totalCardTitle");

    totalValue = new QLabel("--");
    totalValue->setObjectName("totalCardValue");

    auto *totalDescription = new QLabel(
        "Total capacity of the root filesystem"
    );
    totalDescription->setObjectName("mutedText");

    totalLayout->addWidget(totalHeading);
    totalLayout->addWidget(totalValue);
    totalLayout->addWidget(totalDescription);

    mainLayout->addWidget(totalCard);

    // ------------------------------------------------
    // MAIN CONTENT AREA
    // ------------------------------------------------

    auto *contentLayout = new QGridLayout();
    contentLayout->setHorizontalSpacing(16);
    contentLayout->setVerticalSpacing(16);

    // ------------------------------------------------
    // LEFT: DISK USAGE DONUT CARD
    // ------------------------------------------------

    auto *donutCard = new QFrame();
    donutCard->setObjectName("storageCard");
    donutCard->setMinimumWidth(245);

    auto *donutLayout = new QVBoxLayout(donutCard);
    donutLayout->setContentsMargins(17, 17, 17, 17);
    donutLayout->setSpacing(9);

    auto *donutHeading = new QLabel("Root Filesystem");
    donutHeading->setObjectName("sectionTitle");

    donutWidget = new StorageDonutWidget();

    auto *legendLayout = new QVBoxLayout();
    legendLayout->setSpacing(8);

    auto *usedLegend = new QLabel("●  Used space");
    usedLegend->setStyleSheet(
        "color: #a3f477; font-size: 12px;"
    );

    auto *freeLegend = new QLabel("●  Available space");
    freeLegend->setStyleSheet(
        "color: #43cbd7; font-size: 12px;"
    );

    legendLayout->addWidget(usedLegend);
    legendLayout->addWidget(freeLegend);

    donutLayout->addWidget(donutHeading);
    donutLayout->addWidget(donutWidget, 1);
    donutLayout->addLayout(legendLayout);

    // ------------------------------------------------
    // CENTER: STORAGE BREAKDOWN
    // ------------------------------------------------

    auto *breakdownCard = new QFrame();
    breakdownCard->setObjectName("storageCard");

    auto *breakdownLayout = new QVBoxLayout(breakdownCard);
    breakdownLayout->setContentsMargins(20, 18, 20, 18);
    breakdownLayout->setSpacing(17);

    auto *breakdownHeading = new QLabel("Storage Breakdown");
    breakdownHeading->setObjectName("sectionTitle");

    auto *breakdownDescription = new QLabel(
        "Current used and available space on /"
    );
    breakdownDescription->setObjectName("mutedText");

    breakdownLayout->addWidget(breakdownHeading);
    breakdownLayout->addWidget(breakdownDescription);

    // Used space row
    auto *usedHeadingLayout = new QHBoxLayout();

    auto *usedHeading = new QLabel("Used Space");
    usedHeading->setObjectName("cardTitle");

    usedBarValue = new QLabel("--");
    usedBarValue->setObjectName("smallValue");

    usedHeadingLayout->addWidget(usedHeading);
    usedHeadingLayout->addStretch();
    usedHeadingLayout->addWidget(usedBarValue);

    usedBar = new QProgressBar();
    usedBar->setRange(0, 1000);
    usedBar->setTextVisible(false);

    breakdownLayout->addLayout(usedHeadingLayout);
    breakdownLayout->addWidget(usedBar);

    // Available space row
    auto *availableHeadingLayout = new QHBoxLayout();

    auto *availableHeading = new QLabel("Available Space");
    availableHeading->setObjectName("cardTitle");

    availableBarValue = new QLabel("--");
    availableBarValue->setObjectName("smallValue");

    availableHeadingLayout->addWidget(availableHeading);
    availableHeadingLayout->addStretch();
    availableHeadingLayout->addWidget(availableBarValue);

    availableBar = new QProgressBar();
    availableBar->setObjectName("availableBar");
    availableBar->setRange(0, 1000);
    availableBar->setTextVisible(false);

    breakdownLayout->addLayout(availableHeadingLayout);
    breakdownLayout->addWidget(availableBar);

    // Used and available summary
    auto *summaryLayout = new QGridLayout();
    summaryLayout->setHorizontalSpacing(12);
    summaryLayout->setVerticalSpacing(10);

    auto *usedSummaryCard = new QFrame();
    usedSummaryCard->setStyleSheet(
        "background-color: #111d18;"
        "border: 1px solid #304538;"
        "border-radius: 10px;"
    );

    auto *usedSummaryLayout = new QVBoxLayout(usedSummaryCard);
    usedSummaryLayout->setContentsMargins(12, 12, 12, 12);

    auto *usedSummaryTitle = new QLabel("USED");
    usedSummaryTitle->setObjectName("mutedText");

    usedValue = new QLabel("--");
    usedValue->setObjectName("cardValue");

    usedSummaryLayout->addWidget(usedSummaryTitle);
    usedSummaryLayout->addWidget(usedValue);

    auto *availableSummaryCard = new QFrame();
    availableSummaryCard->setStyleSheet(
        "background-color: #101e20;"
        "border: 1px solid #285056;"
        "border-radius: 10px;"
    );

    auto *availableSummaryLayout = new QVBoxLayout(availableSummaryCard);
    availableSummaryLayout->setContentsMargins(12, 12, 12, 12);

    auto *availableSummaryTitle = new QLabel("AVAILABLE");
    availableSummaryTitle->setObjectName("mutedText");

    availableValue = new QLabel("--");
    availableValue->setObjectName("cardValue");

    availableSummaryLayout->addWidget(availableSummaryTitle);
    availableSummaryLayout->addWidget(availableValue);

    summaryLayout->addWidget(usedSummaryCard, 0, 0);
    summaryLayout->addWidget(availableSummaryCard, 0, 1);

    breakdownLayout->addStretch();
    breakdownLayout->addLayout(summaryLayout);

    // Arrange main cards
    contentLayout->addWidget(donutCard, 0, 0);
    contentLayout->addWidget(breakdownCard, 0, 1);

    contentLayout->setColumnStretch(0, 1);
    contentLayout->setColumnStretch(1, 2);

    mainLayout->addLayout(contentLayout, 1);

    // ------------------------------------------------
    // FILESYSTEM INFORMATION
    // ------------------------------------------------

    auto *detailsCard = new QFrame();
    detailsCard->setObjectName("storageCard");

    auto *detailsLayout = new QVBoxLayout(detailsCard);
    detailsLayout->setContentsMargins(19, 17, 19, 17);
    detailsLayout->setSpacing(13);

    auto *detailsHeading = new QLabel("Filesystem Information");
    detailsHeading->setObjectName("sectionTitle");

    detailsLayout->addWidget(detailsHeading);

    auto *separator = new QFrame();
    separator->setObjectName("detailSeparator");
    separator->setFrameShape(QFrame::HLine);

    detailsLayout->addWidget(separator);

    auto *detailsGrid = new QGridLayout();
    detailsGrid->setHorizontalSpacing(30);
    detailsGrid->setVerticalSpacing(12);

    auto addDetail = [detailsGrid](
        int row,
        int column,
        const QString &name,
        QLabel **valueLabel)
    {
        auto *nameLabel = new QLabel(name);
        nameLabel->setObjectName("mutedText");

        *valueLabel = new QLabel("--");
        (*valueLabel)->setObjectName("smallValue");

        detailsGrid->addWidget(nameLabel, row, column * 2);
        detailsGrid->addWidget(*valueLabel, row, column * 2 + 1);
    };

    addDetail(0, 0, "Mount point", &mountValue);
    addDetail(0, 1, "Filesystem", &filesystemValue);
    addDetail(1, 0, "Usage", &usageValue);
    addDetail(1, 1, "Status", &statusValue);

    detailsLayout->addLayout(detailsGrid);

    mainLayout->addWidget(detailsCard);

    // ------------------------------------------------
    // LAST UPDATED
    // ------------------------------------------------

    auto *footerLayout = new QHBoxLayout();

    auto *footerText = new QLabel(
        "Storage information is collected using Linux statvfs."
    );
    footerText->setObjectName("mutedText");

    auto *updatedLabel = new QLabel("Updating...");
    updatedLabel->setObjectName("mutedText");
    updatedLabel->setObjectName("storageUpdatedLabel");

    footerLayout->addWidget(footerText);
    footerLayout->addStretch();
    footerLayout->addWidget(updatedLabel);

    mainLayout->addLayout(footerLayout);
}

// --------------------------------------------------
// CONNECTIONS
// --------------------------------------------------

void StoragePage::setupConnections()
{
    connect(
        refreshTimer,
        &QTimer::timeout,
        this,
        &StoragePage::refreshStorage
    );
}

// --------------------------------------------------
// UPDATE DONUT
// --------------------------------------------------

void StoragePage::updateDonut(double percentage)
{
    if (auto *donut =
            dynamic_cast<StorageDonutWidget *>(donutWidget))
    {
        donut->setPercentage(percentage);
    }
}

// --------------------------------------------------
// REFRESH STORAGE INFORMATION
// --------------------------------------------------

void StoragePage::refreshStorage()
{
    if (!diskMonitor)
        return;

    diskMonitor->update();

    const std::uint64_t total =
        diskMonitor->getTotalSpace();

    const std::uint64_t used =
        diskMonitor->getUsedSpace();

    const std::uint64_t available =
        diskMonitor->getAvailableSpace();

    const double percentage =
        diskMonitor->getUsagePercentage();

    if (total == 0)
    {
        totalValue->setText("Unavailable");
        usedValue->setText("--");
        availableValue->setText("--");

        usedBar->setValue(0);
        availableBar->setValue(0);

        usageValue->setText("--");
        statusValue->setText("Unable to read filesystem");

        updateDonut(0.0);
        return;
    }

    const double usedPercentage =
        static_cast<double>(used) /
        static_cast<double>(total) * 100.0;

    const double availablePercentage =
        static_cast<double>(available) /
        static_cast<double>(total) * 100.0;

    totalValue->setText(formatBytes(total));
    usedValue->setText(formatBytes(used));
    availableValue->setText(formatBytes(available));

    usedBarValue->setText(
        formatBytes(used) +
        "  (" +
        QString::number(usedPercentage, 'f', 1) +
        "%)"
    );

    availableBarValue->setText(
        formatBytes(available) +
        "  (" +
        QString::number(availablePercentage, 'f', 1) +
        "%)"
    );

    usedBar->setValue(
        qBound(
            0,
            static_cast<int>(usedPercentage * 10.0),
            1000
        )
    );

    availableBar->setValue(
        qBound(
            0,
            static_cast<int>(availablePercentage * 10.0),
            1000
        )
    );

    usageValue->setText(
        QString::number(percentage, 'f', 1) + "%"
    );

    mountValue->setText("/");

    const QStorageInfo storageInfo("/");

    if (storageInfo.isValid() && storageInfo.isReady())
    {
        filesystemValue->setText(
            QString::fromUtf8(storageInfo.fileSystemType())
        );
    }
    else
    {
        filesystemValue->setText("Unknown");
    }

    if (percentage >= 90.0)
    {
        statusValue->setText("High usage");
        statusValue->setStyleSheet(
            "color: #ffb86b; font-weight: bold;"
        );
    }
    else
    {
        statusValue->setText("Healthy");
        statusValue->setStyleSheet(
            "color: #a3f477; font-weight: bold;"
        );
    }

    updateDonut(percentage);

    QLabel *updatedLabel =
        findChild<QLabel *>("storageUpdatedLabel");

    if (updatedLabel)
    {
        updatedLabel->setText(
            "Updated " +
            QDateTime::currentDateTime().toString("HH:mm:ss")
        );
    }
}
