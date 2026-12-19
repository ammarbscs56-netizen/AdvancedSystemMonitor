#include "system_info_page.h"

#include "../monitors/memory_monitor.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFrame>
#include <QTimer>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QScrollArea>
#include <QSizePolicy>
#include <QProcess>
#include <QStringList>

#include <sys/utsname.h>
#include <unistd.h>

// --------------------------------------------------
// CONSTRUCTOR
// --------------------------------------------------

SystemInfoPage::SystemInfoPage(QWidget *parent)
    : QWidget(parent),
      refreshTimer(new QTimer(this))
{
    setupUi();

    connect(
        refreshTimer,
        &QTimer::timeout,
        this,
        &SystemInfoPage::refreshSystemInfo
    );

    refreshSystemInfo();

    refreshTimer->start(5000);
}

// --------------------------------------------------
// MAIN UI
// --------------------------------------------------

void SystemInfoPage::setupUi()
{
    setObjectName("systemInfoPage");

    setStyleSheet(R"(
        QWidget#systemInfoPage {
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

        QFrame#overviewCard {
            background-color: #111722;
            border: 1px solid #293448;
            border-radius: 12px;
        }

        QFrame#infoCard {
            background-color: #111722;
            border: 1px solid #293448;
            border-radius: 11px;
        }

        QLabel#sectionTitle {
            color: #f2f5fa;
            font-size: 16px;
            font-weight: bold;
        }

        QLabel#cardHeading {
            color: #929fb2;
            font-size: 11px;
            font-weight: bold;
        }

        QLabel#cardValue {
            color: #f3f6fb;
            font-size: 15px;
            font-weight: bold;
        }

        QLabel#cardDescription {
            color: #7f8da2;
            font-size: 10px;
        }

        QLabel#statusLabel {
            color: #35d8a4;
            font-size: 11px;
            font-weight: bold;
        }

        QLabel#updatedLabel {
            color: #7f8da2;
            font-size: 10px;
        }

        QLabel#overviewValue {
            color: #40c9e7;
            font-size: 22px;
            font-weight: bold;
        }

        QLabel#overviewHeading {
            color: #98a6ba;
            font-size: 11px;
            font-weight: bold;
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
    // ROOT LAYOUT
    // ------------------------------------------------

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);

    auto *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    auto *content = new QWidget();
    content->setObjectName("systemInfoContent");

    content->setStyleSheet(R"(
        QWidget#systemInfoContent {
            background-color: #080b11;
            color: #edf2fa;
        }
    )");

    auto *mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(24, 22, 24, 24);
    mainLayout->setSpacing(15);

    // ------------------------------------------------
    // HEADER
    // ------------------------------------------------

    auto *headerLayout = new QHBoxLayout();

    auto *headingLayout = new QVBoxLayout();
    headingLayout->setSpacing(4);

    auto *title = new QLabel("System Information");
    title->setObjectName("pageTitle");

    auto *subtitle = new QLabel(
        "Hardware, operating system and system configuration details."
    );
    subtitle->setObjectName("subtitle");

    headingLayout->addWidget(title);
    headingLayout->addWidget(subtitle);

    auto *statusLayout = new QVBoxLayout();
    statusLayout->setSpacing(5);

    statusLabel = new QLabel("● SYSTEM ONLINE");
    statusLabel->setObjectName("statusLabel");
    statusLabel->setAlignment(Qt::AlignRight);

    updatedLabel = new QLabel("Waiting for update...");
    updatedLabel->setObjectName("updatedLabel");
    updatedLabel->setAlignment(Qt::AlignRight);

    statusLayout->addWidget(statusLabel);
    statusLayout->addWidget(updatedLabel);

    headerLayout->addLayout(headingLayout);
    headerLayout->addStretch();
    headerLayout->addLayout(statusLayout);

    mainLayout->addLayout(headerLayout);

    // ------------------------------------------------
    // SYSTEM OVERVIEW CARD
    // ------------------------------------------------

    auto *overviewCard = new QFrame();
    overviewCard->setObjectName("overviewCard");

    auto *overviewLayout = new QVBoxLayout(overviewCard);
    overviewLayout->setContentsMargins(20, 18, 20, 18);
    overviewLayout->setSpacing(15);

    auto *overviewTitle = new QLabel("System Overview");
    overviewTitle->setObjectName("sectionTitle");

    overviewLayout->addWidget(overviewTitle);

    auto *overviewGrid = new QGridLayout();
    overviewGrid->setHorizontalSpacing(20);
    overviewGrid->setVerticalSpacing(14);

    auto addOverviewItem = [](
        QGridLayout *grid,
        int row,
        int column,
        const QString &heading,
        QLabel **value)
    {
        auto *container = new QWidget();

        auto *layout = new QVBoxLayout(container);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(5);

        auto *headingLabel = new QLabel(heading);
        headingLabel->setObjectName("overviewHeading");

        *value = new QLabel("--");
        (*value)->setObjectName("overviewValue");
        (*value)->setWordWrap(true);

        layout->addWidget(headingLabel);
        layout->addWidget(*value);

        grid->addWidget(container, row, column);
    };

    addOverviewItem(
        overviewGrid, 0, 0,
        "OPERATING SYSTEM", &osValue
    );

    addOverviewItem(
        overviewGrid, 0, 1,
        "PROCESSOR", &processorValue
    );

    addOverviewItem(
        overviewGrid, 0, 2,
        "CPU CORES", &coresValue
    );

    addOverviewItem(
        overviewGrid, 0, 3,
        "TOTAL MEMORY", &memoryValue
    );

    for (int column = 0; column < 4; ++column)
        overviewGrid->setColumnStretch(column, 1);

    overviewLayout->addLayout(overviewGrid);

    mainLayout->addWidget(overviewCard);

    // ------------------------------------------------
    // HARDWARE AND OS DETAILS
    // ------------------------------------------------

    auto *detailsTitle = new QLabel("Hardware & System Details");
    detailsTitle->setObjectName("sectionTitle");

    mainLayout->addWidget(detailsTitle);

    auto *detailsGrid = new QGridLayout();
    detailsGrid->setSpacing(12);

    auto createInfoCard = [](
        const QString &heading,
        const QString &description,
        QLabel **value)
    {
        auto *card = new QFrame();
        card->setObjectName("infoCard");

        card->setMinimumHeight(112);

        card->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Preferred
        );

        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(17, 14, 17, 14);
        layout->setSpacing(7);

        auto *headingLabel = new QLabel(heading);
        headingLabel->setObjectName("cardHeading");

        *value = new QLabel("--");
        (*value)->setObjectName("cardValue");
        (*value)->setWordWrap(true);

        (*value)->setTextInteractionFlags(
            Qt::TextSelectableByMouse
        );

        auto *descriptionLabel = new QLabel(description);
        descriptionLabel->setObjectName("cardDescription");
        descriptionLabel->setWordWrap(true);

        layout->addWidget(headingLabel);
        layout->addWidget(*value);
        layout->addWidget(descriptionLabel);
        layout->addStretch();

        return card;
    };

    // Kernel
    detailsGrid->addWidget(
        createInfoCard(
            "KERNEL VERSION",
            "Currently running Linux kernel.",
            &kernelValue
        ),
        0, 0
    );

    // Hostname
    detailsGrid->addWidget(
        createInfoCard(
            "HOSTNAME",
            "Name assigned to this computer.",
            &hostnameValue
        ),
        0, 1
    );

    // Architecture
    detailsGrid->addWidget(
        createInfoCard(
            "SYSTEM ARCHITECTURE",
            "CPU and operating system architecture.",
            &architectureValue
        ),
        1, 0
    );

    // Uptime
    detailsGrid->addWidget(
        createInfoCard(
            "SYSTEM UPTIME",
            "Time elapsed since the system started.",
            &uptimeValue
        ),
        1, 1
    );

    mainLayout->addLayout(detailsGrid);

    // ------------------------------------------------
    // FOOTER INFORMATION
    // ------------------------------------------------

    auto *footerCard = new QFrame();
    footerCard->setObjectName("infoCard");

    auto *footerLayout = new QVBoxLayout(footerCard);
    footerLayout->setContentsMargins(18, 14, 18, 14);
    footerLayout->setSpacing(6);

    auto *footerTitle = new QLabel("System Monitoring");
    footerTitle->setObjectName("sectionTitle");

    auto *footerDescription = new QLabel(
        "System information is collected from Linux system interfaces, "
        "including /proc, uname and system configuration files. "
        "Information is refreshed automatically every five seconds."
    );

    footerDescription->setObjectName("cardDescription");
    footerDescription->setWordWrap(true);

    footerLayout->addWidget(footerTitle);
    footerLayout->addWidget(footerDescription);

    mainLayout->addWidget(footerCard);

    mainLayout->addStretch();

    // ------------------------------------------------
    // SCROLL AREA
    // ------------------------------------------------

    scrollArea->setWidget(content);
    rootLayout->addWidget(scrollArea);
}

// --------------------------------------------------
// READ OPERATING SYSTEM NAME
// --------------------------------------------------

QString SystemInfoPage::readOsName() const
{
    QFile file("/etc/os-release");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return "Unknown Linux Distribution";

    QTextStream stream(&file);

    while (!stream.atEnd())
    {
        const QString line = stream.readLine();

        if (line.startsWith("PRETTY_NAME="))
        {
            QString value = line.section('=', 1).trimmed();

            if (value.startsWith('"') && value.endsWith('"'))
                value = value.mid(1, value.length() - 2);

            return value;
        }
    }

    return "Unknown Linux Distribution";
}

// --------------------------------------------------
// READ CPU MODEL
// --------------------------------------------------

QString SystemInfoPage::readCpuModel() const
{
    // First attempt: use lscpu.
    QProcess process;

    process.start("lscpu");

    if (process.waitForFinished(2000) &&
        process.exitStatus() == QProcess::NormalExit &&
        process.exitCode() == 0)
    {
        const QString output =
            QString::fromLocal8Bit(process.readAllStandardOutput());

        const QStringList lines = output.split('\n');

        for (const QString &line : lines)
        {
            if (line.trimmed().startsWith("Model name:"))
            {
                const QString model =
                    line.section(':', 1).trimmed();

                if (!model.isEmpty())
                    return model;
            }
        }
    }

    // Second attempt: inspect /proc/cpuinfo.
    QFile file("/proc/cpuinfo");

    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream stream(&file);

        while (!stream.atEnd())
        {
            const QString line = stream.readLine().trimmed();

            if (line.startsWith("model name") ||
                line.startsWith("Hardware") ||
                line.startsWith("Processor"))
            {
                const QString model =
                    line.section(':', 1).trimmed();

                if (!model.isEmpty())
                    return model;
            }
        }
    }

    return "CPU information unavailable";
}

// --------------------------------------------------
// READ SYSTEM UPTIME
// --------------------------------------------------

QString SystemInfoPage::readUptime() const
{
    QFile file("/proc/uptime");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return "Unavailable";

    QTextStream stream(&file);

    double seconds = 0.0;
    stream >> seconds;

    if (seconds < 0.0)
        return "Unavailable";

    const qint64 totalSeconds =
        static_cast<qint64>(seconds);

    const qint64 days = totalSeconds / 86400;
    const qint64 hours = (totalSeconds % 86400) / 3600;
    const qint64 minutes = (totalSeconds % 3600) / 60;

    return QString("%1 days, %2 hours, %3 minutes")
        .arg(days)
        .arg(hours)
        .arg(minutes);
}

// --------------------------------------------------
// REFRESH SYSTEM INFORMATION
// --------------------------------------------------

void SystemInfoPage::refreshSystemInfo()
{
    struct utsname systemData {};

    if (uname(&systemData) == 0)
    {
        kernelValue->setText(
            QString::fromLocal8Bit(systemData.release)
        );

        hostnameValue->setText(
            QString::fromLocal8Bit(systemData.nodename)
        );

        architectureValue->setText(
            QString::fromLocal8Bit(systemData.machine)
        );
    }
    else
    {
        kernelValue->setText("Unavailable");
        hostnameValue->setText("Unavailable");
        architectureValue->setText("Unavailable");
    }

    // Operating system
    osValue->setText(readOsName());

    // Processor
    processorValue->setText(readCpuModel());

    // Uptime
    uptimeValue->setText(readUptime());

    // CPU cores
    const long cores = sysconf(_SC_NPROCESSORS_ONLN);

    coresValue->setText(
        cores > 0
            ? QString::number(cores)
            : "Unavailable"
    );

    // Memory
    MemoryMonitor memoryMonitor;
    memoryMonitor.update();

    // MemoryMonitor returns memory values in KB.
    const double totalGB =
        static_cast<double>(memoryMonitor.getTotalMemory()) /
        (1024.0 * 1024.0);

    memoryValue->setText(
        totalGB > 0.0
            ? QString::number(totalGB, 'f', 2) + " GB"
            : "Unavailable"
    );

    // Status and timestamp
    statusLabel->setText("● SYSTEM ONLINE");

    updatedLabel->setText(
        "Last updated: " +
        QDateTime::currentDateTime().toString("HH:mm:ss")
    );
}