
#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QWidget>
#include <QVector>
#include <QString>
#include <cstdint>

#include "../monitors/cpu_monitor.h"
#include "../monitors/memory_monitor.h"
#include "../monitors/disk_monitor.h"
#include "../monitors/process_monitor.h"

class QLabel;
class QPushButton;
class QStackedWidget;
class QTimer;
class QFrame;

class QChart;
class QChartView;
class QLineSeries;
class QValueAxis;
class QPieSeries;
class QStackedBarSeries;
class QBarSet;
class QBarCategoryAxis;

class Dashboard : public QWidget
{
public:
    explicit Dashboard(QWidget *parent = nullptr);
    ~Dashboard() override = default;

private:

    // ========================================================
    // MONITORING MODULES
    // ========================================================

    CpuMonitor cpuMonitor;
    MemoryMonitor memoryMonitor;
    DiskMonitor diskMonitor;
    ProcessMonitor processMonitor;

    QTimer *refreshTimer = nullptr;


    // ========================================================
    // MAIN DASHBOARD
    // ========================================================

    QWidget *overviewCardsContainer = nullptr;

    QPushButton *memoryTab = nullptr;
    QPushButton *diskTab = nullptr;
    QPushButton *performanceTab = nullptr;

    QStackedWidget *dashboardPages = nullptr;

    QLabel *lastUpdatedLabel = nullptr;


    // ========================================================
    // OVERVIEW CARDS
    // ========================================================

    QLabel *diskSummaryValue = nullptr;
    QLabel *diskSummaryDetail = nullptr;

    QLabel *activeMemoryValue = nullptr;
    QLabel *activeMemoryDetail = nullptr;

    QLabel *availableMemoryValue = nullptr;
    QLabel *availableMemoryDetail = nullptr;


    // Memory overview disk donut

    QChartView *memoryDiskChartView = nullptr;
    QChart *memoryDiskChart = nullptr;
    QPieSeries *memoryDiskSeries = nullptr;

    QLabel *memoryDiskPercentLabel = nullptr;


    // Memory history charts

    QChartView *memoryUsedChartView = nullptr;
    QChartView *memoryAvailableChartView = nullptr;

    QChart *memoryUsedChart = nullptr;
    QChart *memoryAvailableChart = nullptr;

    QLineSeries *memoryUsedSeries = nullptr;
    QLineSeries *memoryAvailableSeries = nullptr;

    QValueAxis *memoryUsedAxisX = nullptr;
    QValueAxis *memoryUsedAxisY = nullptr;

    QValueAxis *memoryAvailableAxisX = nullptr;
    QValueAxis *memoryAvailableAxisY = nullptr;

    QVector<double> memoryUsedHistory;
    QVector<double> memoryAvailableHistory;


    // ========================================================
    // MEMORY PAGE
    // ========================================================

    QLabel *activeMemoryStat = nullptr;
    QLabel *inactiveMemoryStat = nullptr;
    QLabel *cachedMemoryStat = nullptr;
    QLabel *availableMemoryStat = nullptr;
    QLabel *availablePercentStat = nullptr;

    QLabel *freeMemoryStat = nullptr;
    QLabel *totalMemoryStat = nullptr;
    QLabel *usedMemoryStat = nullptr;
    QLabel *usedPercentStat = nullptr;


    // Memory page CPU chart

    QChartView *memoryCpuChartView = nullptr;
    QChart *memoryCpuChart = nullptr;

    QStackedBarSeries *memoryCpuBarSeries = nullptr;

    QBarSet *memoryCpuUsageSet = nullptr;
    QBarSet *memoryCpuIdleSet = nullptr;

    QBarCategoryAxis *memoryCpuAxisX = nullptr;
    QValueAxis *memoryCpuAxisY = nullptr;


    // ========================================================
    // DISK PAGE
    // ========================================================

    QChartView *diskChartView = nullptr;
    QChart *diskChart = nullptr;
    QPieSeries *diskSeries = nullptr;

    QLabel *diskPercentLabel = nullptr;

    QLabel *diskTotalStat = nullptr;
    QLabel *diskUsedStat = nullptr;
    QLabel *diskFreeStat = nullptr;
    QLabel *diskUsageStat = nullptr;


    // ========================================================
    // PERFORMANCE PAGE
    // ========================================================

    QChartView *cpuChartView = nullptr;
    QChart *cpuChart = nullptr;

    QStackedBarSeries *cpuBarSeries = nullptr;

    QBarSet *cpuUsageSet = nullptr;
    QBarSet *cpuIdleSet = nullptr;

    QBarCategoryAxis *cpuAxisX = nullptr;
    QValueAxis *cpuAxisY = nullptr;

    QLabel *cpuCoreStat = nullptr;
    QLabel *cpuUsageStat = nullptr;
    QLabel *runningProcessStat = nullptr;
    QLabel *memoryPerformanceStat = nullptr;


    // ========================================================
    // UI SETUP
    // ========================================================

    void setupUi();

    void setupOverviewCards();
    void setupTabs();

    void setupMemoryPage();
    void setupDiskPage();
    void setupPerformancePage();

    void setupCharts();
    void setupConnections();


    // ========================================================
    // DASHBOARD NAVIGATION
    // ========================================================

    void switchTab(int index);
    void updateTabStyles();


    // ========================================================
    // DASHBOARD UPDATES
    // ========================================================

    void refreshDashboard();

    void updateMemoryPage();
    void updateDiskPage();
    void updatePerformancePage();

    void updateMemoryCharts();
    void updateCpuChart();


    // ========================================================
    // HELPER FUNCTIONS
    // ========================================================

    QFrame *createMetricCard(
        const QString &title,
        const QString &description,
        QLabel **valueLabel,
        const QString &accentColor
    );

    QFrame *createChartCard(
        const QString &title,
        QChartView **chartView
    );

    QString formatBytes(std::uint64_t bytes) const;

    void styleChart(QChart *chart);
};

#endif // DASHBOARD_H
