
#include "system_info_page.h"

#include "../monitors/memory_monitor.h"

#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFrame>
#include <QTimer>
#include <QFile>
#include <QTextStream>
#include <QSysInfo>
#include <QDateTime>

#include <sys/utsname.h>
#include <unistd.h>

SystemInfoPage::SystemInfoPage(QWidget *parent)
    : QWidget(parent),
      refreshTimer(new QTimer(this))
{
    setupUi();
    refreshSystemInfo();

    connect(refreshTimer, &QTimer::timeout,
            this, &SystemInfoPage::refreshSystemInfo);

    refreshTimer->start(5000);
}

void SystemInfoPage::setupUi()
{
    setStyleSheet(R"(
        QWidget {
            background-color: #0B1120;
            color: #E5E7EB;
            font-family: "Ubuntu";
        }

        QLabel#pageTitle {
            color: #F8FAFC;
            font-size: 26px;
            font-weight: 700;
        }

        QLabel#subtitle {
            color: #94A3B8;
            font-size: 13px;
        }

        QFrame#infoCard {
            background-color: #151F32;
            border: 1px solid #26354D;
            border-radius: 12px;
        }
    )");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 28, 30, 28);
    mainLayout->setSpacing(22);

    auto *title = new QLabel("System Information");
    title->setObjectName("pageTitle");

    auto *subtitle = new QLabel(
        "Hardware, operating system and system configuration details."
    );
    subtitle->setObjectName("subtitle");

    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    auto *infoCard = new QFrame;
    infoCard->setObjectName("infoCard");

    auto *cardLayout = new QVBoxLayout(infoCard);
    cardLayout->setContentsMargins(24, 24, 24, 24);
    cardLayout->setSpacing(18);

    auto *sectionTitle = new QLabel("System Overview");
    sectionTitle->setStyleSheet(
        "font-size: 18px; font-weight: 700; color: #F8FAFC;"
    );

    auto *grid = new QGridLayout;
    grid->setHorizontalSpacing(35);
    grid->setVerticalSpacing(22);

    auto addInfo = [&](int row, int column,
                       const QString &heading, QLabel **value)
    {
        auto *container = new QWidget;
        auto *layout = new QVBoxLayout(container);

        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(7);

        auto *headingLabel = new QLabel(heading);
        headingLabel->setStyleSheet(
            "color: #94A3B8; font-size: 13px;"
        );

        *value = new QLabel("--");
        (*value)->setWordWrap(true);
        (*value)->setStyleSheet(
            "color: #F8FAFC; font-size: 15px; font-weight: 600;"
        );

        layout->addWidget(headingLabel);
        layout->addWidget(*value);

        grid->addWidget(container, row, column);
    };

    addInfo(0, 0, "Operating System", &osValue);
    addInfo(0, 1, "Kernel Version", &kernelValue);

    addInfo(1, 0, "Hostname", &hostnameValue);
    addInfo(1, 1, "Architecture", &architectureValue);

    addInfo(2, 0, "Processor", &processorValue);
    addInfo(2, 1, "CPU Cores", &coresValue);

    addInfo(3, 0, "Total Memory", &memoryValue);
    addInfo(3, 1, "System Uptime", &uptimeValue);

    cardLayout->addWidget(sectionTitle);
    cardLayout->addLayout(grid);

    mainLayout->addWidget(infoCard);
    mainLayout->addStretch();
}

QString SystemInfoPage::readOsName() const
{
    QFile file("/etc/os-release");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return "Unknown Linux Distribution";
    }

    QTextStream stream(&file);

    while (!stream.atEnd()) {
        QString line = stream.readLine();

        if (line.startsWith("PRETTY_NAME=")) {
            QString value = line.section('=', 1);
            value.remove('"');
            return value;
        }
    }

    return "Unknown Linux Distribution";
}

QString SystemInfoPage::readCpuModel() const
{
    QFile file("/proc/cpuinfo");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return "Unavailable";
    }

    QTextStream stream(&file);

    while (!stream.atEnd()) {
        QString line = stream.readLine();

        if (line.startsWith("model name")) {
            return line.section(':', 1).trimmed();
        }
    }

    return "Unavailable";
}

QString SystemInfoPage::readUptime() const
{
    QFile file("/proc/uptime");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return "Unavailable";
    }

    QTextStream stream(&file);

    double seconds = 0;
    stream >> seconds;

    const qint64 totalSeconds = static_cast<qint64>(seconds);

    const qint64 days = totalSeconds / 86400;
    const qint64 hours = (totalSeconds % 86400) / 3600;
    const qint64 minutes = (totalSeconds % 3600) / 60;

    return QString("%1 days, %2 hours, %3 minutes")
        .arg(days)
        .arg(hours)
        .arg(minutes);
}

void SystemInfoPage::refreshSystemInfo()
{
    struct utsname systemData {};

    if (uname(&systemData) == 0) {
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

    osValue->setText(readOsName());
    processorValue->setText(readCpuModel());
    uptimeValue->setText(readUptime());

    const long cores = sysconf(_SC_NPROCESSORS_ONLN);

    coresValue->setText(
        cores > 0 ? QString::number(cores) : "Unavailable"
    );

    MemoryMonitor memoryMonitor;
    memoryMonitor.update();

    const double totalGB =
        static_cast<double>(memoryMonitor.getTotalMemory()) /
        (1024.0 * 1024.0 * 1024.0);

    memoryValue->setText(
        QString::number(totalGB, 'f', 2) + " GB"
    );
}
