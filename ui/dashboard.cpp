
#include "dashboard.h"

#include <QStyle>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QTimer>
#include <QFrame>
#include <QScrollArea>
#include <QDateTime>
#include <QStringList>
#include <QPainter>
#include <QColor>
#include <QFont>
#include <QPen>
#include <QMargins>
#include <QAbstractAxis>
#include <QFile>
#include <QTextStream>

#include <QChart>
#include <QChartView>
#include <QLineSeries>
#include <QValueAxis>
#include <QPieSeries>
#include <QPieSlice>
#include <QStackedBarSeries>
#include <QBarSet>
#include <QBarCategoryAxis>
#include <QLegend>

#include <algorithm>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <fstream>
#include <utility>

// ============================================================
// CONSTRUCTOR
// ============================================================

Dashboard::Dashboard(QWidget *parent)
    : QWidget(parent),
      refreshTimer(new QTimer(this))
{
    setupUi();

    // Prime the monitors before chart construction so the per-core chart
    // is created with the real logical-core count, not a one-core fallback.
    cpuMonitor.update();
    memoryMonitor.update();
    diskMonitor.update();
    processMonitor.update();

    setupCharts();
    setupConnections();

    refreshDashboard();
    switchTab(0);

    refreshTimer->start(1000);
}

// ============================================================
// MAIN UI
// ============================================================

void Dashboard::setupUi()
{
    setObjectName("dashboardPage");
    setStyleSheet(R"(
        QWidget#dashboardPage, QWidget#dashboardContent {
            background-color: #090b10;
            color: #edf0f6;
            font-family: "Ubuntu";
        }
        QScrollArea { background: #090b10; border: none; }
        QLabel { color: #edf0f6; background: transparent; }
        QLabel#pageTitle { color: #f7f8fb; font-size: 24px; font-weight: 700; }
        QLabel#mutedText { color: #858d9b; font-size: 10px; }
        QLabel#liveText { color: #13d6a0; font-size: 10px; font-weight: 700; }
        QLabel#cardHeading { color: #eef1f7; font-size: 12px; font-weight: 700; }
        QLabel#cardDescription { color: #8d95a3; font-size: 9px; }
        QLabel#largeValue { color: #ffffff; font-size: 21px; font-weight: 700; }
        QLabel#statTitle { color: #e8ebf2; font-size: 11px; font-weight: 650; }
        QLabel#statValue { color: #ffffff; font-size: 19px; font-weight: 650; }
        QLabel#statDescription { color: #929aa8; font-size: 9px; }
        QFrame#dashboardCard, QFrame#statCard {
            background-color: #11151d;
            border: 1px solid #2a303b;
            border-radius: 11px;
        }
        QPushButton#dashboardTab {
            background: transparent;
            color: #929aa8;
            border: none;
            border-bottom: 2px solid transparent;
            padding: 8px 10px 10px 10px;
            font-size: 12px;
            font-weight: 500;
        }
        QPushButton#dashboardTab:hover { color: #ffffff; }
        QPushButton#dashboardTab:checked {
            color: #ffffff;
            font-weight: 700;
            border-bottom: 2px solid #a855f7;
        }
        QScrollBar:vertical { background: #090b10; width: 7px; border: none; }
        QScrollBar::handle:vertical { background: #3a414e; border-radius: 3px; min-height: 24px; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
    )");

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    auto *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto *content = new QWidget;
    content->setObjectName("dashboardContent");

    auto *mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(18, 13, 18, 15);
    mainLayout->setSpacing(10);

    // Header and live state
    auto *headerLayout = new QHBoxLayout;
    auto *title = new QLabel("Monitoring");
    title->setObjectName("pageTitle");
    headerLayout->addWidget(title);
    headerLayout->addStretch();

    auto *liveLabel = new QLabel("LIVE");
    liveLabel->setObjectName("mutedText");
    auto *liveDot = new QLabel("●");
    liveDot->setStyleSheet("color: #13d6a0; font-size: 12px;");
    auto *liveText = new QLabel("ACTIVE");
    liveText->setObjectName("liveText");
    headerLayout->addWidget(liveLabel);
    headerLayout->addSpacing(5);
    headerLayout->addWidget(liveDot);
    headerLayout->addSpacing(4);
    headerLayout->addWidget(liveText);
    mainLayout->addLayout(headerLayout);

    // These three cards remain visible while the lower tabs change.
    setupOverviewCards();
    mainLayout->addWidget(overviewCardsContainer);

    // Tabs are deliberately below the permanent overview cards.
    setupTabs();
    auto *tabBar = new QWidget;
    auto *tabLayout = new QHBoxLayout(tabBar);
    tabLayout->setContentsMargins(0, 0, 0, 0);
    tabLayout->setSpacing(15);
    tabLayout->addWidget(memoryTab);
    tabLayout->addWidget(diskTab);
    tabLayout->addWidget(performanceTab);
    tabLayout->addStretch();
    lastUpdatedLabel = new QLabel("Updated --:--:--");
    lastUpdatedLabel->setObjectName("mutedText");
    tabLayout->addWidget(lastUpdatedLabel);
    mainLayout->addWidget(tabBar);

    auto *separator = new QFrame;
    separator->setFrameShape(QFrame::HLine);
    separator->setStyleSheet("color: #262c36; background: #262c36; max-height: 1px;");
    mainLayout->addWidget(separator);

    dashboardPages = new QStackedWidget;
    dashboardPages->setObjectName("dashboardPages");
    dashboardPages->setStyleSheet("QStackedWidget { background: transparent; border: none; }");

    setupMemoryPage();
    setupDiskPage();
    setupPerformancePage();

    mainLayout->addWidget(dashboardPages, 1);
    scrollArea->setWidget(content);
    rootLayout->addWidget(scrollArea);
}


void Dashboard::setupOverviewCards()
{
    overviewCardsContainer = new QWidget;
    auto *row = new QGridLayout(overviewCardsContainer);
    row->setContentsMargins(0, 0, 0, 0);
    row->setHorizontalSpacing(12);
    row->setVerticalSpacing(0);

    auto makeCard = [](const QString &titleText, const QString &subtitleText)
    {
        auto *card = new QFrame;
        card->setObjectName("dashboardCard");
        card->setMinimumHeight(275);
        card->setMaximumHeight(290);
        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(14, 11, 14, 10);
        layout->setSpacing(4);
        auto *title = new QLabel(titleText);
        title->setObjectName("cardHeading");
        auto *subtitle = new QLabel(subtitleText);
        subtitle->setObjectName("cardDescription");
        subtitle->setWordWrap(true);
        layout->addWidget(title);
        layout->addWidget(subtitle);
        return std::pair<QFrame *, QVBoxLayout *>(card, layout);
    };

    // Disk capacity card with a compact donut.
    auto diskPair = makeCard("◉  Disk Space", "The amount of space used on the disk");
    auto *diskChartArea = new QWidget;
    diskChartArea->setMinimumHeight(130);
    auto *diskChartLayout = new QGridLayout(diskChartArea);
    diskChartLayout->setContentsMargins(0, 0, 0, 0);
    memoryDiskChartView = new QChartView;
    memoryDiskChartView->setRenderHint(QPainter::Antialiasing);
    memoryDiskChartView->setFrameShape(QFrame::NoFrame);
    memoryDiskChartView->setStyleSheet("background: transparent; border: none;");
    diskChartLayout->addWidget(memoryDiskChartView, 0, 0);
    memoryDiskPercentLabel = new QLabel("Used\n--%");
    memoryDiskPercentLabel->setAlignment(Qt::AlignCenter);
    memoryDiskPercentLabel->setStyleSheet("color: #ffffff; font-size: 18px; font-weight: 700;");
    diskChartLayout->addWidget(memoryDiskPercentLabel, 0, 0, Qt::AlignCenter);
    diskPair.second->addWidget(diskChartArea, 1);
    diskSummaryValue = new QLabel("-- free");
    diskSummaryValue->setObjectName("largeValue");
    diskSummaryValue->setAlignment(Qt::AlignCenter);
    diskSummaryDetail = new QLabel("-- used of -- total");
    diskSummaryDetail->setObjectName("cardDescription");
    diskSummaryDetail->setAlignment(Qt::AlignCenter);
    diskPair.second->addWidget(diskSummaryValue);
    diskPair.second->addWidget(diskSummaryDetail);

    // Active memory card with a cyan history chart.
    auto activePair = makeCard("▦  Active Memory", "Memory actively being used by applications and processes");
    auto *activeValueRow = new QHBoxLayout;
    activeMemoryValue = new QLabel("-- GB");
    activeMemoryValue->setObjectName("largeValue");
    activeMemoryDetail = new QLabel("Active memory use");
    activeMemoryDetail->setObjectName("cardDescription");
    activeValueRow->addWidget(activeMemoryValue);
    activeValueRow->addStretch();
    activePair.second->addLayout(activeValueRow);
    activePair.second->addWidget(activeMemoryDetail);
    memoryUsedChartView = new QChartView;
    memoryUsedChartView->setRenderHint(QPainter::Antialiasing);
    memoryUsedChartView->setFrameShape(QFrame::NoFrame);
    memoryUsedChartView->setMinimumHeight(135);
    memoryUsedChartView->setStyleSheet("background: transparent; border: none;");
    activePair.second->addWidget(memoryUsedChartView, 1);

    // Memory used card with a gold history chart.
    auto usedPair = makeCard("▱  Memory Used", "Used, cached and buffered memory");
    auto *usedValueRow = new QHBoxLayout;
    availableMemoryValue = new QLabel("-- GB");
    availableMemoryValue->setObjectName("largeValue");
    availableMemoryDetail = new QLabel("Total memory use");
    availableMemoryDetail->setObjectName("cardDescription");
    usedValueRow->addWidget(availableMemoryValue);
    usedValueRow->addStretch();
    usedPair.second->addLayout(usedValueRow);
    usedPair.second->addWidget(availableMemoryDetail);
    memoryAvailableChartView = new QChartView;
    memoryAvailableChartView->setRenderHint(QPainter::Antialiasing);
    memoryAvailableChartView->setFrameShape(QFrame::NoFrame);
    memoryAvailableChartView->setMinimumHeight(135);
    memoryAvailableChartView->setStyleSheet("background: transparent; border: none;");
    usedPair.second->addWidget(memoryAvailableChartView, 1);

    row->addWidget(diskPair.first, 0, 0);
    row->addWidget(activePair.first, 0, 1);
    row->addWidget(usedPair.first, 0, 2);
    row->setColumnStretch(0, 1);
    row->setColumnStretch(1, 1);
    row->setColumnStretch(2, 1);
}

// ============================================================
// TAB SETUP
// ============================================================

void Dashboard::setupTabs()
{
    memoryTab = new QPushButton("Memory Usage");
    diskTab = new QPushButton("Disk Usage");
    performanceTab = new QPushButton("System Performance");

    QList<QPushButton *> tabs = {
        memoryTab,
        diskTab,
        performanceTab
    };

    for (QPushButton *tab : tabs)
    {
        tab->setObjectName("dashboardTab");
        tab->setCheckable(true);
        tab->setAutoExclusive(true);
        tab->setCursor(Qt::PointingHandCursor);
        tab->setMinimumHeight(34);
    }

    connect(memoryTab, &QPushButton::clicked,
            this, [this]() { switchTab(0); });

    connect(diskTab, &QPushButton::clicked,
            this, [this]() { switchTab(1); });

    connect(performanceTab, &QPushButton::clicked,
            this, [this]() { switchTab(2); });
}

void Dashboard::switchTab(int index)
{
    if (!dashboardPages)
        return;

    if (index < 0 || index >= dashboardPages->count())
        return;

    dashboardPages->setCurrentIndex(index);

    memoryTab->setChecked(index == 0);
    diskTab->setChecked(index == 1);
    performanceTab->setChecked(index == 2);

    updateTabStyles();

    if (index == 0)
        updateMemoryPage();
    else if (index == 1)
        updateDiskPage();
    else
        updatePerformancePage();
}

void Dashboard::updateTabStyles()
{
    // Checked state is styled by the stylesheet.
    memoryTab->style()->unpolish(memoryTab);
    memoryTab->style()->polish(memoryTab);

    diskTab->style()->unpolish(diskTab);
    diskTab->style()->polish(diskTab);

    performanceTab->style()->unpolish(performanceTab);
    performanceTab->style()->polish(performanceTab);
}

// ============================================================
// MEMORY PAGE
// ============================================================

void Dashboard::setupMemoryPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    auto *statsLayout = new QGridLayout;
    statsLayout->setContentsMargins(0, 0, 0, 0);
    statsLayout->setHorizontalSpacing(10);
    statsLayout->setVerticalSpacing(9);

    statsLayout->addWidget(createMetricCard("Active Memory", "Memory actively used by applications and processes", &activeMemoryStat, "#7ed957"), 0, 0);
    statsLayout->addWidget(createMetricCard("Inactive Memory", "Memory not recently accessed", &inactiveMemoryStat, "#28b8ed"), 0, 1);
    statsLayout->addWidget(createMetricCard("Cached Memory", "Cached data held in RAM", &cachedMemoryStat, "#a855f7"), 0, 2);
    statsLayout->addWidget(createMetricCard("Available Memory", "Memory available for new applications", &availableMemoryStat, "#84cc16"), 0, 3);
    statsLayout->addWidget(createMetricCard("Available Memory %", "Percentage of total RAM currently available", &availablePercentStat, "#a855f7"), 0, 4);

    statsLayout->addWidget(createMetricCard("Free Memory", "Completely unused physical memory", &freeMemoryStat, "#22d3ee"), 1, 0);
    statsLayout->addWidget(createMetricCard("Total Memory", "Total physical memory", &totalMemoryStat, "#a855f7"), 1, 1);
    statsLayout->addWidget(createMetricCard("Used Memory", "Total memory currently in use", &usedMemoryStat, "#facc15"), 1, 2);
    statsLayout->addWidget(createMetricCard("Used Memory %", "Percentage of total memory currently in use", &usedPercentStat, "#a855f7"), 1, 3);
    for (int i = 0; i < 5; ++i) statsLayout->setColumnStretch(i, 1);
    layout->addLayout(statsLayout);

    auto *cpuCard = new QFrame;
    cpuCard->setObjectName("dashboardCard");
    cpuCard->setMinimumHeight(230);
    cpuCard->setMaximumHeight(255);
    auto *cpuLayout = new QVBoxLayout(cpuCard);
    cpuLayout->setContentsMargins(14, 10, 14, 9);
    auto *cpuHeader = new QHBoxLayout;
    auto *cpuTitle = new QLabel("▦  CPU Usage");
    cpuTitle->setObjectName("cardHeading");
    cpuHeader->addWidget(cpuTitle);
    cpuHeader->addStretch();
    auto *usageLegend = new QLabel("■ Usage");
    usageLegend->setStyleSheet("color: #27d5e6; font-size: 10px;");
    auto *idleLegend = new QLabel("■ Idle");
    idleLegend->setStyleSheet("color: #626a78; font-size: 10px;");
    cpuHeader->addWidget(usageLegend);
    cpuHeader->addSpacing(12);
    cpuHeader->addWidget(idleLegend);
    cpuLayout->addLayout(cpuHeader);
    memoryCpuChartView = new QChartView;
    memoryCpuChartView->setRenderHint(QPainter::Antialiasing);
    memoryCpuChartView->setFrameShape(QFrame::NoFrame);
    memoryCpuChartView->setStyleSheet("background: transparent; border: none;");
    cpuLayout->addWidget(memoryCpuChartView, 1);
    layout->addWidget(cpuCard);
    layout->addStretch(1);

    dashboardPages->addWidget(page);
}


// ============================================================
// DISK PAGE
// ============================================================

void Dashboard::setupDiskPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);

    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto *heading = new QLabel("Storage Overview");
    heading->setObjectName("sectionHeading");
    layout->addWidget(heading);

    auto *topLayout = new QHBoxLayout;
    topLayout->setSpacing(12);

    auto *chartCard = new QFrame;
    chartCard->setObjectName("dashboardCard");
    chartCard->setMinimumHeight(300);

    auto *chartLayout = new QVBoxLayout(chartCard);
    chartLayout->setContentsMargins(14, 12, 14, 12);

    auto *chartHeading = new QLabel("Disk Space Usage");
    chartHeading->setObjectName("cardHeading");

    chartLayout->addWidget(chartHeading);

    auto *diskContainer = new QWidget;
    auto *diskContainerLayout = new QGridLayout(diskContainer);
    diskContainerLayout->setContentsMargins(0, 0, 0, 0);

    diskChartView = new QChartView;
    diskChartView->setRenderHint(QPainter::Antialiasing);
    diskChartView->setFrameShape(QFrame::NoFrame);
    diskChartView->setStyleSheet("background: transparent; border: none;");

    diskContainerLayout->addWidget(diskChartView, 0, 0);

    diskPercentLabel = new QLabel("--%");
    diskPercentLabel->setAlignment(Qt::AlignCenter);
    diskPercentLabel->setStyleSheet(
        "font-size: 24px; font-weight: bold; color: white;"
    );

    diskContainerLayout->addWidget(
        diskPercentLabel, 0, 0, Qt::AlignCenter
    );

    chartLayout->addWidget(diskContainer, 1);

    auto *statsCard = new QFrame;
    statsCard->setObjectName("dashboardCard");
    statsCard->setMinimumWidth(220);

    auto *statsLayout = new QVBoxLayout(statsCard);
    statsLayout->setContentsMargins(15, 14, 15, 14);
    statsLayout->setSpacing(15);

    auto addDiskStat = [statsLayout](
        const QString &title,
        QLabel **value,
        const QString &color)
    {
        auto *group = new QVBoxLayout;
        group->setSpacing(3);

        auto *label = new QLabel(title);
        label->setObjectName("cardDescription");

        *value = new QLabel("--");
        (*value)->setObjectName("largeValue");
        (*value)->setStyleSheet(
            QString("color: %1; font-size: 19px; font-weight: bold;")
                .arg(color)
        );

        group->addWidget(label);
        group->addWidget(*value);

        statsLayout->addLayout(group);
    };

    addDiskStat("Total Capacity", &diskTotalStat, "#ffffff");
    addDiskStat("Used Space", &diskUsedStat, "#27c99b");
    addDiskStat("Free Space", &diskFreeStat, "#84cc16");
    addDiskStat("Usage Percentage", &diskUsageStat, "#f59e0b");

    statsLayout->addStretch();

    topLayout->addWidget(chartCard, 2);
    topLayout->addWidget(statsCard, 1);

    layout->addLayout(topLayout);
    layout->addStretch();

    dashboardPages->addWidget(page);
}

// ============================================================
// PERFORMANCE PAGE
// ============================================================

void Dashboard::setupPerformancePage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);

    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto *heading = new QLabel("System Performance");
    heading->setObjectName("sectionHeading");

    layout->addWidget(heading);

    auto *statsLayout = new QGridLayout;
    statsLayout->setHorizontalSpacing(10);
    statsLayout->setVerticalSpacing(8);

    statsLayout->addWidget(
        createMetricCard(
            "CPU Usage",
            "Current processor utilization",
            &cpuUsageStat,
            "#22d3ee"
        ), 0, 0
    );

    statsLayout->addWidget(
        createMetricCard(
            "CPU Cores",
            "Logical processor cores",
            &cpuCoreStat,
            "#a855f7"
        ), 0, 1
    );

    statsLayout->addWidget(
        createMetricCard(
            "Running Processes",
            "Processes detected by the monitor",
            &runningProcessStat,
            "#84cc16"
        ), 0, 2
    );

    statsLayout->addWidget(
        createMetricCard(
            "Memory Usage",
            "Current RAM utilization",
            &memoryPerformanceStat,
            "#f59e0b"
        ), 0, 3
    );

    for (int i = 0; i < 4; ++i)
        statsLayout->setColumnStretch(i, 1);

    layout->addLayout(statsLayout);

    auto *cpuCard = new QFrame;
    cpuCard->setObjectName("dashboardCard");
    cpuCard->setMinimumHeight(330);

    auto *cpuLayout = new QVBoxLayout(cpuCard);
    cpuLayout->setContentsMargins(14, 12, 14, 12);
    cpuLayout->setSpacing(7);

    auto *cpuHeader = new QHBoxLayout;

    auto *cpuTitle = new QLabel("CPU Usage Per Core");
    cpuTitle->setObjectName("cardHeading");

    cpuHeader->addWidget(cpuTitle);
    cpuHeader->addStretch();

    auto *usageLegend = new QLabel("■ Usage");
    usageLegend->setStyleSheet("color: #20c9d8; font-size: 10px;");

    auto *idleLegend = new QLabel("■ Idle");
    idleLegend->setStyleSheet("color: #555b66; font-size: 10px;");

    cpuHeader->addWidget(usageLegend);
    cpuHeader->addSpacing(10);
    cpuHeader->addWidget(idleLegend);

    cpuLayout->addLayout(cpuHeader);

    cpuChartView = new QChartView;
    cpuChartView->setRenderHint(QPainter::Antialiasing);
    cpuChartView->setFrameShape(QFrame::NoFrame);
    cpuChartView->setStyleSheet("background: transparent; border: none;");
    cpuChartView->setMinimumHeight(260);

    cpuLayout->addWidget(cpuChartView, 1);

    layout->addWidget(cpuCard);
    layout->addStretch();

    dashboardPages->addWidget(page);
}

// ============================================================
// METRIC CARD
// ============================================================

QFrame *Dashboard::createMetricCard(
    const QString &title,
    const QString &description,
    QLabel **valueLabel,
    const QString &accentColor)
{
    auto *card = new QFrame;
    card->setObjectName("statCard");
    card->setMinimumHeight(100);
    card->setMaximumHeight(112);

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(10, 7, 9, 7);
    layout->setSpacing(3);

    auto *headingLayout = new QHBoxLayout;
    headingLayout->setSpacing(5);

    auto *indicator = new QLabel("●");
    indicator->setStyleSheet(
        QString("color: %1; font-size: 9px;").arg(accentColor)
    );

    auto *heading = new QLabel(title);
    heading->setObjectName("statTitle");

    headingLayout->addWidget(indicator);
    headingLayout->addWidget(heading);
    headingLayout->addStretch();

    *valueLabel = new QLabel("--");
    (*valueLabel)->setObjectName("statValue");

    auto *detail = new QLabel(description);
    detail->setObjectName("statDescription");
    detail->setWordWrap(true);

    layout->addLayout(headingLayout);
    layout->addWidget(*valueLabel);
    layout->addWidget(detail);

    return card;
}

// ============================================================
// CHART CARD
// ============================================================

QFrame *Dashboard::createChartCard(
    const QString &title,
    QChartView **chartView)
{
    auto *card = new QFrame;
    card->setObjectName("dashboardCard");

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(12, 9, 12, 7);
    layout->setSpacing(3);

    auto *heading = new QLabel(title);
    heading->setObjectName("cardHeading");

    layout->addWidget(heading);

    auto *view = new QChartView;
    view->setRenderHint(QPainter::Antialiasing);
    view->setFrameShape(QFrame::NoFrame);
    view->setStyleSheet("background: transparent; border: none;");

    layout->addWidget(view, 1);

    *chartView = view;

    return card;
}

// ============================================================
// CHART SETUP
// ============================================================

void Dashboard::setupCharts()
{
    // Memory used chart

    memoryUsedSeries = new QLineSeries;
    memoryUsedSeries->setColor(QColor("#28c5dc"));
    memoryUsedSeries->setPen(QPen(QColor("#28c5dc"), 2));

    memoryUsedChart = new QChart;
    memoryUsedChart->addSeries(memoryUsedSeries);
    memoryUsedChart->legend()->hide();

    memoryUsedAxisX = new QValueAxis;
    memoryUsedAxisY = new QValueAxis;

    memoryUsedAxisX->setRange(0, 59);
    memoryUsedAxisY->setRange(0, 8);
    memoryUsedAxisX->setLabelsVisible(false);
    memoryUsedAxisY->setLabelFormat("%.0f GB");
    memoryUsedAxisY->setTickCount(3);

    memoryUsedChart->addAxis(memoryUsedAxisX, Qt::AlignBottom);
    memoryUsedChart->addAxis(memoryUsedAxisY, Qt::AlignLeft);

    memoryUsedSeries->attachAxis(memoryUsedAxisX);
    memoryUsedSeries->attachAxis(memoryUsedAxisY);

    styleChart(memoryUsedChart);
    memoryUsedChartView->setChart(memoryUsedChart);

    // Memory available chart

    memoryAvailableSeries = new QLineSeries;
    memoryAvailableSeries->setColor(QColor("#e6c65b"));
    memoryAvailableSeries->setPen(QPen(QColor("#e6c65b"), 2));

    memoryAvailableChart = new QChart;
    memoryAvailableChart->addSeries(memoryAvailableSeries);
    memoryAvailableChart->legend()->hide();

    memoryAvailableAxisX = new QValueAxis;
    memoryAvailableAxisY = new QValueAxis;

    memoryAvailableAxisX->setRange(0, 59);
    memoryAvailableAxisY->setRange(0, 8);
    memoryAvailableAxisX->setLabelsVisible(false);
    memoryAvailableAxisY->setLabelFormat("%.0f GB");
    memoryAvailableAxisY->setTickCount(3);

    memoryAvailableChart->addAxis(
        memoryAvailableAxisX, Qt::AlignBottom
    );

    memoryAvailableChart->addAxis(
        memoryAvailableAxisY, Qt::AlignLeft
    );

    memoryAvailableSeries->attachAxis(memoryAvailableAxisX);
    memoryAvailableSeries->attachAxis(memoryAvailableAxisY);

    styleChart(memoryAvailableChart);
    memoryAvailableChartView->setChart(memoryAvailableChart);

    // Independent disk summary donut on the Memory page.
    memoryDiskSeries = new QPieSeries;
    memoryDiskSeries->setHoleSize(0.76);
    memoryDiskSeries->setPieSize(0.82);
    memoryDiskSeries->append("Used", 1);
    memoryDiskSeries->append("Available", 99);
    memoryDiskSeries->slices()[0]->setBrush(QColor("#27c99b"));
    memoryDiskSeries->slices()[1]->setBrush(QColor("#30343e"));

    for (QPieSlice *slice : memoryDiskSeries->slices())
    {
        slice->setPen(Qt::NoPen);
        slice->setLabelVisible(false);
    }

    memoryDiskChart = new QChart;
    memoryDiskChart->addSeries(memoryDiskSeries);
    memoryDiskChart->legend()->hide();
    memoryDiskChart->setBackgroundBrush(QColor("#11141b"));
    memoryDiskChart->setBackgroundVisible(true);
    memoryDiskChart->setPlotAreaBackgroundVisible(false);
    memoryDiskChart->setBackgroundRoundness(0);
    memoryDiskChart->setMargins(QMargins(0, 0, 0, 0));
    memoryDiskChartView->setChart(memoryDiskChart);

    // Disk page donut

    diskSeries = new QPieSeries;
    diskSeries->setHoleSize(0.76);
    diskSeries->setPieSize(0.82);

    diskSeries->append("Used", 1);
    diskSeries->append("Available", 99);

    diskSeries->slices()[0]->setBrush(QColor("#27c99b"));
    diskSeries->slices()[1]->setBrush(QColor("#30343e"));

    for (QPieSlice *slice : diskSeries->slices())
    {
        slice->setPen(Qt::NoPen);
        slice->setLabelVisible(false);
    }

    diskChart = new QChart;
    diskChart->addSeries(diskSeries);
    diskChart->legend()->hide();
    diskChart->setBackgroundBrush(QColor("#11141b"));
    diskChart->setBackgroundVisible(true);
    diskChart->setPlotAreaBackgroundVisible(false);
    diskChart->setBackgroundRoundness(0);
    diskChart->setMargins(QMargins(0, 0, 0, 0));

    diskChartView->setChart(diskChart);

    // CPU stacked bars

    cpuUsageSet = new QBarSet("Usage");
    cpuIdleSet = new QBarSet("Idle");

    cpuUsageSet->setColor(QColor("#20c9d8"));
    cpuIdleSet->setColor(QColor("#555b66"));

    const auto cores = cpuMonitor.getCoreUsages();

    QStringList categories;

    for (std::size_t i = 0; i < cores.size(); ++i)
    {
        cpuUsageSet->append(0);
        cpuIdleSet->append(100);

        categories.append(
            QString("CPU %1").arg(i + 1)
        );
    }

    if (categories.isEmpty())
    {
        categories.append("CPU 1");
        cpuUsageSet->append(0);
        cpuIdleSet->append(100);
    }

    cpuBarSeries = new QStackedBarSeries;
    cpuBarSeries->append(cpuUsageSet);
    cpuBarSeries->append(cpuIdleSet);
    cpuBarSeries->setBarWidth(0.48);

    cpuChart = new QChart;
    cpuChart->addSeries(cpuBarSeries);
    cpuChart->legend()->hide();

    cpuAxisX = new QBarCategoryAxis;
    cpuAxisX->append(categories);

    cpuAxisY = new QValueAxis;
    cpuAxisY->setRange(0, 100);
    cpuAxisY->setLabelFormat("%.0f%%");
    cpuAxisY->setTickCount(6);

    cpuChart->addAxis(cpuAxisX, Qt::AlignBottom);
    cpuChart->addAxis(cpuAxisY, Qt::AlignLeft);

    cpuBarSeries->attachAxis(cpuAxisX);
    cpuBarSeries->attachAxis(cpuAxisY);

    styleChart(cpuChart);
    cpuChartView->setChart(cpuChart);

    // The Memory tab has its own compact copy of the per-core chart.
    memoryCpuUsageSet = new QBarSet("Usage");
    memoryCpuIdleSet = new QBarSet("Idle");
    memoryCpuUsageSet->setColor(QColor("#25d1df"));
    memoryCpuIdleSet->setColor(QColor("#626a78"));
    for (std::size_t i = 0; i < categories.size(); ++i)
    {
        memoryCpuUsageSet->append(0);
        memoryCpuIdleSet->append(100);
    }
    memoryCpuBarSeries = new QStackedBarSeries;
    memoryCpuBarSeries->append(memoryCpuUsageSet);
    memoryCpuBarSeries->append(memoryCpuIdleSet);
    memoryCpuBarSeries->setBarWidth(0.42);
    memoryCpuChart = new QChart;
    memoryCpuChart->addSeries(memoryCpuBarSeries);
    memoryCpuChart->legend()->hide();
    memoryCpuChart->setBackgroundVisible(true);
    memoryCpuChart->setBackgroundBrush(QColor("#11151d"));
    memoryCpuChart->setPlotAreaBackgroundVisible(true);
    memoryCpuChart->setPlotAreaBackgroundBrush(QColor("#11151d"));
    memoryCpuChart->setBackgroundRoundness(0);
    memoryCpuChart->setMargins(QMargins(3, 3, 3, 3));
    memoryCpuAxisX = new QBarCategoryAxis;
    memoryCpuAxisX->append(categories);
    memoryCpuAxisY = new QValueAxis;
    memoryCpuAxisY->setRange(0, 100);
    memoryCpuAxisY->setLabelFormat("%.0f%%");
    memoryCpuAxisY->setTickCount(6);
    memoryCpuChart->addAxis(memoryCpuAxisX, Qt::AlignBottom);
    memoryCpuChart->addAxis(memoryCpuAxisY, Qt::AlignLeft);
    memoryCpuBarSeries->attachAxis(memoryCpuAxisX);
    memoryCpuBarSeries->attachAxis(memoryCpuAxisY);
    styleChart(memoryCpuChart);
    memoryCpuChartView->setChart(memoryCpuChart);
}

// ============================================================
// CHART STYLING
// ============================================================

void Dashboard::styleChart(QChart *chart)
{
    chart->setBackgroundVisible(true);
    chart->setBackgroundBrush(QColor("#11141b"));
    chart->setPlotAreaBackgroundVisible(true);
    chart->setPlotAreaBackgroundBrush(QColor("#11141b"));
    chart->setBackgroundRoundness(0);
    chart->setMargins(QMargins(3, 3, 3, 3));

    QFont axisFont;
    axisFont.setPointSize(7);

    for (QAbstractAxis *axis : chart->axes())
    {
        axis->setLabelsColor(QColor("#858b98"));
        axis->setLinePenColor(QColor("#303540"));
        axis->setGridLineColor(QColor("#292e38"));
        axis->setLabelsFont(axisFont);
    }
}

// ============================================================
// CONNECTIONS
// ============================================================

void Dashboard::setupConnections()
{
    connect(
        refreshTimer,
        &QTimer::timeout,
        this,
        &Dashboard::refreshDashboard
    );
}

// ============================================================
// BYTE FORMATTING
// ============================================================

QString Dashboard::formatBytes(std::uint64_t bytes) const
{
    const double value = static_cast<double>(bytes);

    const double kb = 1024.0;
    const double mb = kb * 1024.0;
    const double gb = mb * 1024.0;
    const double tb = gb * 1024.0;

    if (value >= tb)
        return QString::number(value / tb, 'f', 2) + " TB";

    if (value >= gb)
        return QString::number(value / gb, 'f', 2) + " GB";

    if (value >= mb)
        return QString::number(value / mb, 'f', 2) + " MB";

    if (value >= kb)
        return QString::number(value / kb, 'f', 2) + " KB";

    return QString::number(bytes) + " B";
}

// ============================================================
// REFRESH
// ============================================================

void Dashboard::refreshDashboard()
{
    cpuMonitor.update();
    memoryMonitor.update();
    diskMonitor.update();
    processMonitor.update();

    updateMemoryPage();
    updateDiskPage();
    updatePerformancePage();

    lastUpdatedLabel->setText(
        "Updated " +
        QDateTime::currentDateTime().toString("hh:mm:ss")
    );
}

// ============================================================
// MEMORY UPDATE
// ============================================================

void Dashboard::updateMemoryPage()
{
    const std::uint64_t total = memoryMonitor.getTotalMemory();
    const std::uint64_t used = memoryMonitor.getUsedMemory();
    const std::uint64_t available = memoryMonitor.getAvailableMemory();
    const double usedPercent = memoryMonitor.getUsagePercentage();
    const double availablePercent = total > 0
        ? (static_cast<double>(available) / static_cast<double>(total)) * 100.0
        : 0.0;

    std::map<std::string, std::uint64_t> values;
    std::ifstream file("/proc/meminfo");
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream stream(line);
        std::string label;
        std::uint64_t value = 0;
        stream >> label >> value;
        if (!label.empty())
        {
            if (label.back() == ':') label.pop_back();
            values[label] = value * 1024;
        }
    }
    auto getValue = [&values](const std::string &key) -> std::uint64_t
    {
        const auto it = values.find(key);
        return it == values.end() ? 0 : it->second;
    };

    const std::uint64_t active = getValue("Active");
    activeMemoryValue->setText(formatBytes(active));
    activeMemoryDetail->setText("Active memory use");
    availableMemoryValue->setText(formatBytes(used));
    availableMemoryDetail->setText("Total memory use");

    activeMemoryStat->setText(formatBytes(active));
    inactiveMemoryStat->setText(formatBytes(getValue("Inactive")));
    cachedMemoryStat->setText(formatBytes(getValue("Cached")));
    availableMemoryStat->setText(formatBytes(available));
    availablePercentStat->setText(QString::number(availablePercent, 'f', 2) + "%");
    freeMemoryStat->setText(formatBytes(getValue("MemFree")));
    totalMemoryStat->setText(formatBytes(total));
    usedMemoryStat->setText(formatBytes(used));
    usedPercentStat->setText(QString::number(usedPercent, 'f', 2) + "%");

    updateMemoryCharts();
}


// ============================================================
// DISK UPDATE
// ============================================================

void Dashboard::updateDiskPage()
{
    const double usage = std::clamp(
        diskMonitor.getUsagePercentage(),
        0.0,
        100.0
    );

    const std::uint64_t total = diskMonitor.getTotalSpace();
    const std::uint64_t used = diskMonitor.getUsedSpace();
    const std::uint64_t free = diskMonitor.getAvailableSpace();

    const QString usageText = QString::number(usage, 'f', 1) + "%";
    diskPercentLabel->setText(usageText);
    memoryDiskPercentLabel->setText(QString("Used\n%1").arg(usageText));

    diskSummaryValue->setText(formatBytes(free) + " free");

    diskSummaryDetail->setText(
        QString("%1 used of %2 total")
            .arg(formatBytes(used))
            .arg(formatBytes(total))
    );

    diskTotalStat->setText(formatBytes(total));
    diskUsedStat->setText(formatBytes(used));
    diskFreeStat->setText(formatBytes(free));

    diskUsageStat->setText(
        QString::number(usage, 'f', 2) + "%"
    );

    const double usedSlice = std::max(usage, 0.001);
    const double freeSlice = std::max(100.0 - usage, 0.001);

    if (diskSeries && diskSeries->slices().size() >= 2)
    {
        diskSeries->slices()[0]->setValue(usedSlice);
        diskSeries->slices()[1]->setValue(freeSlice);
    }

    if (memoryDiskSeries && memoryDiskSeries->slices().size() >= 2)
    {
        memoryDiskSeries->slices()[0]->setValue(usedSlice);
        memoryDiskSeries->slices()[1]->setValue(freeSlice);
    }
}

// ============================================================
// PERFORMANCE UPDATE
// ============================================================

void Dashboard::updatePerformancePage()
{
    const std::vector<double> usages =
        cpuMonitor.getCoreUsages();

    double totalUsage = 0.0;

    for (double value : usages)
        totalUsage += value;

    const double averageUsage =
        usages.empty()
            ? 0.0
            : totalUsage / usages.size();

    cpuUsageStat->setText(
        QString::number(averageUsage, 'f', 1) + "%"
    );

    cpuCoreStat->setText(
        QString::number(usages.size())
    );

    runningProcessStat->setText(QString::number(processMonitor.getProcesses().size()));

    memoryPerformanceStat->setText(
        QString::number(
            memoryMonitor.getUsagePercentage(), 'f', 1
        ) + "%"
    );

    updateCpuChart();
}

// ============================================================
// MEMORY HISTORY
// ============================================================

void Dashboard::updateMemoryCharts()
{
    if (!memoryUsedSeries || !memoryAvailableSeries ||
        !memoryUsedAxisX || !memoryUsedAxisY ||
        !memoryAvailableAxisX || !memoryAvailableAxisY)
        return;

    std::uint64_t activeBytes = 0;
    {
        std::ifstream file("/proc/meminfo");
        std::string label;
        std::uint64_t value = 0;
        std::string unit;
        while (file >> label >> value >> unit)
        {
            if (label == "Active:")
            {
                activeBytes = value * 1024;
                break;
            }
            std::string remainder;
            std::getline(file, remainder);
        }
    }

    const double activeGB = static_cast<double>(activeBytes) / (1024.0 * 1024.0 * 1024.0);
    const double usedGB = static_cast<double>(memoryMonitor.getUsedMemory()) / (1024.0 * 1024.0 * 1024.0);
    const double totalGB = static_cast<double>(memoryMonitor.getTotalMemory()) / (1024.0 * 1024.0 * 1024.0);

    if (memoryUsedHistory.size() >= 60) memoryUsedHistory.removeFirst();
    if (memoryAvailableHistory.size() >= 60) memoryAvailableHistory.removeFirst();
    memoryUsedHistory.append(activeGB);
    memoryAvailableHistory.append(usedGB);

    memoryUsedSeries->clear();
    memoryAvailableSeries->clear();
    for (int i = 0; i < memoryUsedHistory.size(); ++i)
    {
        memoryUsedSeries->append(i, memoryUsedHistory[i]);
        memoryAvailableSeries->append(i, memoryAvailableHistory[i]);
    }

    const double maximum = std::max(1.0, totalGB);
    memoryUsedAxisY->setRange(0, maximum);
    memoryAvailableAxisY->setRange(0, maximum);
    memoryUsedAxisX->setRange(0, std::max(59, static_cast<int>(memoryUsedHistory.size()) - 1));
    memoryAvailableAxisX->setRange(0, std::max(59, static_cast<int>(memoryAvailableHistory.size()) - 1));
}


// ============================================================
// CPU CHART UPDATE
// ============================================================

void Dashboard::updateCpuChart()
{
    const std::vector<double> usages = cpuMonitor.getCoreUsages();
    auto updateSets = [&usages](QBarSet *usageSet, QBarSet *idleSet)
    {
        if (!usageSet || !idleSet) return;
        const int count = std::min(static_cast<int>(usages.size()), static_cast<int>(usageSet->count()));
        for (int i = 0; i < count; ++i)
        {
            const double usage = std::clamp(usages[static_cast<std::size_t>(i)], 0.0, 100.0);
            usageSet->replace(i, usage);
            idleSet->replace(i, 100.0 - usage);
        }
    };
    updateSets(cpuUsageSet, cpuIdleSet);
    updateSets(memoryCpuUsageSet, memoryCpuIdleSet);
}

