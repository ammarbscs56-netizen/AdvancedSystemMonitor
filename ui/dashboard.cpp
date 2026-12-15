
#include "dashboard.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QProgressBar>
#include <QTimer>
#include <QFrame>
#include <QScrollArea>
#include <QTableWidget>
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QBrush>
#include <QColor>
#include <QFont>
#include <QChart>
#include <QChartView>
#include <QLineSeries>
#include <QValueAxis>
#include <QLegend>

#include <algorithm>
#include <vector>
#include <string>

Dashboard::Dashboard(QWidget *parent)
    : QWidget(parent),
      refreshTimer(new QTimer(this)),
      cpuValueLabel(nullptr),
      cpuDetailLabel(nullptr),
      cpuProgressBar(nullptr),
      memoryValueLabel(nullptr),
      memoryDetailLabel(nullptr),
      memoryProgressBar(nullptr),
      diskValueLabel(nullptr),
      diskDetailLabel(nullptr),
      diskProgressBar(nullptr),
      processValueLabel(nullptr),
      processDetailLabel(nullptr),
      cpuChart(nullptr),
      memoryChart(nullptr),
      cpuChartView(nullptr),
      memoryChartView(nullptr),
      cpuSeries(nullptr),
      memorySeries(nullptr),
      cpuAxisX(nullptr),
      cpuAxisY(nullptr),
      memoryAxisX(nullptr),
      memoryAxisY(nullptr),
      coreContainer(nullptr),
      coreLayout(nullptr),
      processTable(nullptr),
      uptimeLabel(nullptr),
      statusLabel(nullptr),
      lastUpdatedLabel(nullptr)
{
    setupUi();
    setupCharts();
    setupConnections();

    refreshDashboard();
    refreshTimer->start(1000);
}

void Dashboard::setupUi()
{
    setStyleSheet(R"(
        QWidget {
            background-color: #0b1220;
            color: #e8eef7;
            font-family: "Ubuntu";
        }

        QLabel#pageTitle {
            color: #ffffff;
            font-size: 27px;
            font-weight: 700;
        }

        QLabel#pageSubtitle {
            color: #91a4ba;
            font-size: 13px;
        }

        QFrame#resourceCard,
        QFrame#sectionCard {
            background-color: #142235;
            border: 1px solid #293d55;
            border-radius: 11px;
        }

        QLabel#cardTitle {
            color: #a6b6ca;
            font-size: 12px;
            font-weight: 600;
        }

        QLabel#cardValue {
            color: #ffffff;
            font-size: 27px;
            font-weight: 700;
        }

        QLabel#cardDetail {
            color: #91a4ba;
            font-size: 12px;
        }

        QLabel#sectionTitle {
            color: #f1f5f9;
            font-size: 16px;
            font-weight: 700;
        }

        QProgressBar {
            background-color: #26374b;
            border: none;
            border-radius: 5px;
            min-height: 9px;
            max-height: 9px;
        }

        QProgressBar::chunk {
            background-color: #079bea;
            border-radius: 5px;
        }

        QTableWidget {
            background-color: #142235;
            alternate-background-color: #172a40;
            color: #e8eef7;
            border: none;
            gridline-color: #293d55;
            selection-background-color: #1b456c;
            selection-color: white;
            font-size: 12px;
        }

        QHeaderView::section {
            background-color: #192b40;
            color: #a6b6ca;
            border: none;
            border-bottom: 1px solid #293d55;
            padding: 10px 7px;
            font-weight: 600;
        }

        QScrollArea {
            border: none;
            background-color: #0b1220;
        }

        QScrollBar:vertical {
            background-color: #0b1220;
            width: 8px;
            margin: 0;
        }

        QScrollBar::handle:vertical {
            background-color: #334b65;
            border-radius: 4px;
            min-height: 25px;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0;
        }
    )");

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    auto *scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    auto *content = new QWidget;
    auto *mainLayout = new QVBoxLayout(content);

    mainLayout->setContentsMargins(30, 25, 30, 28);
    mainLayout->setSpacing(19);

    // Header
    auto *headerLayout = new QHBoxLayout;

    auto *headingLayout = new QVBoxLayout;
    headingLayout->setSpacing(5);

    auto *title = new QLabel("System Overview");
    title->setObjectName("pageTitle");

    auto *subtitle = new QLabel(
        "Real-time overview of your system resources and processes."
    );
    subtitle->setObjectName("pageSubtitle");

    headingLayout->addWidget(title);
    headingLayout->addWidget(subtitle);

    auto *statusContainer = new QHBoxLayout;
    statusContainer->setSpacing(7);

    auto *statusDot = new QLabel("●");
    statusDot->setStyleSheet("color: #22c55e; font-size: 12px;");

    statusLabel = new QLabel("Monitoring Active");
    statusLabel->setStyleSheet(
        "color: #86efac; font-size: 12px; font-weight: 600;"
    );

    statusContainer->addWidget(statusDot);
    statusContainer->addWidget(statusLabel);

    headerLayout->addLayout(headingLayout);
    headerLayout->addStretch();
    headerLayout->addLayout(statusContainer);

    mainLayout->addLayout(headerLayout);

    // Resource cards
    auto *cardsLayout = new QGridLayout;
    cardsLayout->setSpacing(13);

    cardsLayout->addWidget(
        createResourceCard(
            "CPU USAGE",
            "Overall processor utilization",
            &cpuValueLabel,
            &cpuDetailLabel,
            &cpuProgressBar,
            "#08a9ff"
        ), 0, 0
    );

    cardsLayout->addWidget(
        createResourceCard(
            "MEMORY USAGE",
            "Physical memory utilization",
            &memoryValueLabel,
            &memoryDetailLabel,
            &memoryProgressBar,
            "#a78bfa"
        ), 0, 1
    );

    cardsLayout->addWidget(
        createResourceCard(
            "DISK USAGE",
            "Root filesystem utilization",
            &diskValueLabel,
            &diskDetailLabel,
            &diskProgressBar,
            "#22c55e"
        ), 0, 2
    );

    cardsLayout->addWidget(
        createResourceCard(
            "PROCESSES",
            "Currently detected processes",
            &processValueLabel,
            &processDetailLabel,
            nullptr,
            "#f59e0b",
            false
        ), 0, 3
    );

    for (int column = 0; column < 4; ++column) {
        cardsLayout->setColumnStretch(column, 1);
    }

    mainLayout->addLayout(cardsLayout);

    // Performance charts
    auto *chartsLayout = new QGridLayout;
    chartsLayout->setSpacing(14);

    auto *cpuChartCard = createSectionCard("CPU Performance");
    auto *cpuCardLayout =
        qobject_cast<QVBoxLayout *>(cpuChartCard->layout());

    cpuChartView = new QChartView;
    cpuChartView->setRenderHint(QPainter::Antialiasing);
    cpuChartView->setMinimumHeight(220);
    cpuCardLayout->addWidget(cpuChartView);

    auto *memoryChartCard = createSectionCard("Memory Performance");
    auto *memoryCardLayout =
        qobject_cast<QVBoxLayout *>(memoryChartCard->layout());

    memoryChartView = new QChartView;
    memoryChartView->setRenderHint(QPainter::Antialiasing);
    memoryChartView->setMinimumHeight(220);
    memoryCardLayout->addWidget(memoryChartView);

    chartsLayout->addWidget(cpuChartCard, 0, 0);
    chartsLayout->addWidget(memoryChartCard, 0, 1);
    chartsLayout->setColumnStretch(0, 1);
    chartsLayout->setColumnStretch(1, 1);

    mainLayout->addLayout(chartsLayout);

    // CPU cores
    auto *coreCard = createSectionCard("CPU Core Usage");

    coreContainer = new QFrame;
    coreContainer->setStyleSheet("background: transparent; border: none;");

    coreLayout = new QVBoxLayout(coreContainer);
    coreLayout->setContentsMargins(0, 5, 0, 0);
    coreLayout->setSpacing(12);

    auto *coreCardLayout =
        qobject_cast<QVBoxLayout *>(coreCard->layout());

    coreCardLayout->addWidget(coreContainer);

    mainLayout->addWidget(coreCard);

    // Top processes
    auto *processCard = createSectionCard("Top 5 Processes");

    processTable = new QTableWidget(0, 4);
    processTable->setHorizontalHeaderLabels({
        "PID",
        "PROCESS NAME",
        "CPU USAGE",
        "MEMORY"
    });

    processTable->verticalHeader()->setVisible(false);
    processTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    processTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    processTable->setSelectionMode(QAbstractItemView::SingleSelection);
    processTable->setAlternatingRowColors(true);
    processTable->setShowGrid(false);
    processTable->setMinimumHeight(210);

    processTable->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::ResizeToContents
    );

    processTable->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::Stretch
    );

    processTable->horizontalHeader()->setSectionResizeMode(
        2, QHeaderView::ResizeToContents
    );

    processTable->horizontalHeader()->setSectionResizeMode(
        3, QHeaderView::ResizeToContents
    );

    auto *processCardLayout =
        qobject_cast<QVBoxLayout *>(processCard->layout());

    processCardLayout->addWidget(processTable);

    mainLayout->addWidget(processCard);

    // System status footer
    auto *footerCard = createSectionCard("System Status");

    auto *footerLayout = new QHBoxLayout;
    footerLayout->setSpacing(30);

    auto createFooterItem = [](const QString &heading, QLabel **value)
    {
        auto *container = new QWidget;
        auto *layout = new QVBoxLayout(container);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(5);

        auto *titleLabel = new QLabel(heading);
        titleLabel->setStyleSheet(
            "color: #91a4ba; font-size: 12px;"
        );

        *value = new QLabel("--");
        (*value)->setStyleSheet(
            "color: #f1f5f9; font-size: 14px; font-weight: 600;"
        );

        layout->addWidget(titleLabel);
        layout->addWidget(*value);

        return container;
    };

    footerLayout->addWidget(
        createFooterItem("SYSTEM UPTIME", &uptimeLabel)
    );

    footerLayout->addWidget(
        createFooterItem("MONITORING STATUS", &statusLabel)
    );

    footerLayout->addWidget(
        createFooterItem("LAST UPDATED", &lastUpdatedLabel)
    );

    auto *footerCardLayout =
        qobject_cast<QVBoxLayout *>(footerCard->layout());

    footerCardLayout->addLayout(footerLayout);

    mainLayout->addWidget(footerCard);
    mainLayout->addStretch();

    scrollArea->setWidget(content);
    rootLayout->addWidget(scrollArea);
}

QFrame *Dashboard::createResourceCard(
    const QString &title,
    const QString &description,
    QLabel **valueLabel,
    QLabel **detailLabel,
    QProgressBar **progressBar,
    const QString &accentColor,
    bool showProgress)
{
    auto *card = new QFrame;
    card->setObjectName("resourceCard");
    card->setMinimumHeight(145);

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(17, 15, 17, 15);
    layout->setSpacing(8);

    auto *titleLabel = new QLabel(title);
    titleLabel->setObjectName("cardTitle");

    auto *value = new QLabel("--");
    value->setObjectName("cardValue");

    auto *detail = new QLabel(description);
    detail->setObjectName("cardDetail");
    detail->setWordWrap(true);

    layout->addWidget(titleLabel);
    layout->addWidget(value);
    layout->addWidget(detail);

    *valueLabel = value;
    *detailLabel = detail;

    if (showProgress && progressBar != nullptr) {
        auto *bar = new QProgressBar;
        bar->setRange(0, 100);
        bar->setValue(0);
        bar->setTextVisible(false);

        bar->setStyleSheet(
            QString(
                "QProgressBar::chunk { background-color: %1; "
                "border-radius: 5px; }"
            ).arg(accentColor)
        );

        layout->addWidget(bar);
        *progressBar = bar;
    }

    layout->addStretch();

    return card;
}

QFrame *Dashboard::createSectionCard(const QString &title)
{
    auto *card = new QFrame;
    card->setObjectName("sectionCard");

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 16, 18, 17);
    layout->setSpacing(13);

    auto *heading = new QLabel(title);
    heading->setObjectName("sectionTitle");

    layout->addWidget(heading);

    return card;
}

void Dashboard::setupCharts()
{
    cpuSeries = new QLineSeries;
    memorySeries = new QLineSeries;

    cpuSeries->setName("CPU");
    memorySeries->setName("Memory");

    cpuSeries->setColor(QColor("#08a9ff"));
    memorySeries->setColor(QColor("#a78bfa"));

    for (int i = 0; i < 60; ++i) {
        cpuHistory.append(0.0);
        memoryHistory.append(0.0);

        cpuSeries->append(i, 0.0);
        memorySeries->append(i, 0.0);
    }

    cpuChart = new QChart;
    cpuChart->addSeries(cpuSeries);
    cpuChart->setTitle("");
    cpuChart->legend()->hide();

    cpuAxisX = new QValueAxis;
    cpuAxisY = new QValueAxis;

    cpuAxisX->setRange(0, 59);
    cpuAxisY->setRange(0, 100);
    cpuAxisY->setLabelFormat("%d%%");
    cpuAxisX->setLabelsVisible(false);

    cpuChart->addAxis(cpuAxisX, Qt::AlignBottom);
    cpuChart->addAxis(cpuAxisY, Qt::AlignLeft);

    cpuSeries->attachAxis(cpuAxisX);
    cpuSeries->attachAxis(cpuAxisY);

    styleChart(cpuChart);
    cpuChartView->setChart(cpuChart);

    memoryChart = new QChart;
    memoryChart->addSeries(memorySeries);
    memoryChart->setTitle("");
    memoryChart->legend()->hide();

    memoryAxisX = new QValueAxis;
    memoryAxisY = new QValueAxis;

    memoryAxisX->setRange(0, 59);
    memoryAxisY->setRange(0, 100);
    memoryAxisY->setLabelFormat("%d%%");
    memoryAxisX->setLabelsVisible(false);

    memoryChart->addAxis(memoryAxisX, Qt::AlignBottom);
    memoryChart->addAxis(memoryAxisY, Qt::AlignLeft);

    memorySeries->attachAxis(memoryAxisX);
    memorySeries->attachAxis(memoryAxisY);

    styleChart(memoryChart);
    memoryChartView->setChart(memoryChart);
}

void Dashboard::styleChart(QChart *chart)
{
    chart->setBackgroundBrush(QBrush(QColor("#142235")));
    chart->setPlotAreaBackgroundBrush(QBrush(QColor("#142235")));
    chart->setPlotAreaBackgroundVisible(true);
    chart->setMargins(QMargins(5, 5, 5, 5));

    QFont labelFont;
    labelFont.setPointSize(8);

    for (QAbstractAxis *axis : chart->axes()) {
        axis->setLabelsColor(QColor("#91a4ba"));
        axis->setLinePenColor(QColor("#33475f"));
        axis->setGridLineColor(QColor("#293d55"));
        axis->setLabelsFont(labelFont);
    }
}

void Dashboard::setupConnections()
{
    connect(
        refreshTimer,
        &QTimer::timeout,
        this,
        &Dashboard::refreshDashboard
    );
}

QString Dashboard::formatBytes(std::uint64_t bytes) const
{
    const double gb =
        static_cast<double>(bytes) / (1024.0 * 1024.0 * 1024.0);

    if (gb >= 1024.0) {
        return QString::number(gb / 1024.0, 'f', 2) + " TB";
    }

    return QString::number(gb, 'f', 2) + " GB";
}

QString Dashboard::readUptime() const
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

    return QString("%1d %2h %3m")
        .arg(days)
        .arg(hours)
        .arg(minutes);
}

void Dashboard::refreshDashboard()
{
    cpuMonitor.update();
    memoryMonitor.update();
    diskMonitor.update();
    processMonitor.update();

    updateResourceCards();
    updateCharts();
    updateCoreUsage();
    updateTopProcesses();
    updateSystemStatus();
}

void Dashboard::updateResourceCards()
{
    const double cpuUsage = cpuMonitor.getOverallUsage();

    const double memoryUsage =
        memoryMonitor.getUsagePercentage();

    const double diskUsage =
        diskMonitor.getUsagePercentage();

    const auto totalMemory = memoryMonitor.getTotalMemory();
    const auto usedMemory = memoryMonitor.getUsedMemory();
    const auto availableMemory = memoryMonitor.getAvailableMemory();

    const auto totalDisk = diskMonitor.getTotalSpace();
    const auto usedDisk = diskMonitor.getUsedSpace();
    const auto availableDisk = diskMonitor.getAvailableSpace();

    const auto processes = processMonitor.getProcesses();

    cpuValueLabel->setText(
        QString::number(cpuUsage, 'f', 1) + "%"
    );

    cpuDetailLabel->setText(
        QString("%1 logical cores")
            .arg(cpuMonitor.getCoreUsages().size())
    );

    cpuProgressBar->setValue(
        qBound(0, static_cast<int>(cpuUsage), 100)
    );

    memoryValueLabel->setText(
        QString::number(memoryUsage, 'f', 1) + "%"
    );

    memoryDetailLabel->setText(
        formatBytes(usedMemory) + " / " + formatBytes(totalMemory)
    );

    memoryProgressBar->setValue(
        qBound(0, static_cast<int>(memoryUsage), 100)
    );

    diskValueLabel->setText(
        QString::number(diskUsage, 'f', 1) + "%"
    );

    diskDetailLabel->setText(
        formatBytes(usedDisk) + " / " + formatBytes(totalDisk)
    );

    diskProgressBar->setValue(
        qBound(0, static_cast<int>(diskUsage), 100)
    );

    processValueLabel->setText(
        QString::number(processes.size())
    );

    processDetailLabel->setText(
        QString("Available RAM: %1").arg(formatBytes(availableMemory))
    );

    Q_UNUSED(availableDisk);
}

void Dashboard::updateCharts()
{
    const double cpuUsage = cpuMonitor.getOverallUsage();
    const double memoryUsage = memoryMonitor.getUsagePercentage();

    if (cpuHistory.size() >= 60) {
        cpuHistory.removeFirst();
    }

    if (memoryHistory.size() >= 60) {
        memoryHistory.removeFirst();
    }

    cpuHistory.append(cpuUsage);
    memoryHistory.append(memoryUsage);

    cpuSeries->clear();
    memorySeries->clear();

    for (int i = 0; i < cpuHistory.size(); ++i) {
        cpuSeries->append(i, cpuHistory[i]);
        memorySeries->append(i, memoryHistory[i]);
    }
}

void Dashboard::updateCoreUsage()
{
    const std::vector<double> usages =
        cpuMonitor.getCoreUsages();

    if (coreBars.size() != static_cast<int>(usages.size())) {
        QLayoutItem *item;

        while ((item = coreLayout->takeAt(0)) != nullptr) {
            if (item->widget()) {
                item->widget()->deleteLater();
            }

            delete item;
        }

        coreLabels.clear();
        coreBars.clear();

        for (std::size_t i = 0; i < usages.size(); ++i) {
            auto *row = new QWidget;
            auto *rowLayout = new QHBoxLayout(row);

            rowLayout->setContentsMargins(0, 0, 0, 0);
            rowLayout->setSpacing(12);

            auto *name = new QLabel(
                QString("Core %1").arg(i + 1)
            );

            name->setFixedWidth(65);
            name->setStyleSheet(
                "color: #a6b6ca; font-size: 12px;"
            );

            auto *bar = new QProgressBar;
            bar->setRange(0, 100);
            bar->setTextVisible(false);
            bar->setFixedHeight(10);

            auto *percentage = new QLabel("0%");
            percentage->setFixedWidth(48);
            percentage->setAlignment(Qt::AlignRight);

            percentage->setStyleSheet(
                "color: #d7e1ee; font-size: 12px;"
            );

            rowLayout->addWidget(name);
            rowLayout->addWidget(bar, 1);
            rowLayout->addWidget(percentage);

            coreLayout->addWidget(row);

            coreLabels.append(percentage);
            coreBars.append(bar);
        }
    }

    for (std::size_t i = 0; i < usages.size(); ++i) {
        const double usage = usages[i];

        coreBars[static_cast<int>(i)]->setValue(
            qBound(0, static_cast<int>(usage), 100)
        );

        coreLabels[static_cast<int>(i)]->setText(
            QString::number(usage, 'f', 1) + "%"
        );
    }
}

void Dashboard::updateTopProcesses()
{
    std::vector<ProcessInfo> processes =
        processMonitor.getProcesses();

    std::sort(
        processes.begin(),
        processes.end(),
        [](const ProcessInfo &a, const ProcessInfo &b)
        {
            return a.cpuUsage > b.cpuUsage;
        }
    );

    const int rowCount =
        std::min(5, static_cast<int>(processes.size()));

    processTable->setRowCount(rowCount);

    for (int row = 0; row < rowCount; ++row) {
        const ProcessInfo &process = processes[row];

        auto *pidItem = new QTableWidgetItem(
            QString::number(process.pid)
        );

        auto *nameItem = new QTableWidgetItem(
            QString::fromStdString(process.name)
        );

        auto *cpuItem = new QTableWidgetItem(
            QString::number(process.cpuUsage, 'f', 1) + "%"
        );

        const double memoryMB =
            static_cast<double>(process.memoryUsage) /
            (1024.0 * 1024.0);

        auto *memoryItem = new QTableWidgetItem(
            QString::number(memoryMB, 'f', 1) + " MB"
        );

        pidItem->setTextAlignment(Qt::AlignCenter);
        cpuItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        memoryItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        processTable->setItem(row, 0, pidItem);
        processTable->setItem(row, 1, nameItem);
        processTable->setItem(row, 2, cpuItem);
        processTable->setItem(row, 3, memoryItem);

        processTable->setRowHeight(row, 34);
    }
}

void Dashboard::updateSystemStatus()
{
    uptimeLabel->setText(readUptime());

    statusLabel->setText("Active");

    lastUpdatedLabel->setText(
        QDateTime::currentDateTime().toString("hh:mm:ss")
    );
}
