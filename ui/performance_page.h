
#ifndef PERFORMANCE_PAGE_H
#define PERFORMANCE_PAGE_H

#include <QWidget>
#include <QVector>
#include <vector>
#include <cstdint>

#include "../monitors/cpu_monitor.h"
#include "../monitors/memory_monitor.h"

class QLabel;
class QTimer;
class QFrame;

class QChart;
class QChartView;
class QLineSeries;
class QValueAxis;
class QBarSeries;
class QBarSet;
class QBarCategoryAxis;

class PerformancePage : public QWidget
{
public:
    explicit PerformancePage(QWidget *parent = nullptr);

private:
    // Existing monitoring modules
    CpuMonitor cpuMonitor;
    MemoryMonitor memoryMonitor;

    // Timer
    QTimer *refreshTimer = nullptr;

    // System information
    QLabel *systemCpuLabel = nullptr;
    QLabel *systemCoresLabel = nullptr;
    QLabel *systemOsLabel = nullptr;
    QLabel *systemKernelLabel = nullptr;

    // Summary cards
    QLabel *cpuValueLabel = nullptr;
    QLabel *memoryValueLabel = nullptr;
    QLabel *swapValueLabel = nullptr;
    QLabel *diskValueLabel = nullptr;

    QLabel *cpuDetailLabel = nullptr;
    QLabel *memoryDetailLabel = nullptr;
    QLabel *swapDetailLabel = nullptr;
    QLabel *diskDetailLabel = nullptr;

    // Charts
    QChart *cpuChart = nullptr;
    QChart *memoryChart = nullptr;
    QChart *swapChart = nullptr;
    QChart *coreChart = nullptr;

    QChartView *cpuChartView = nullptr;
    QChartView *memoryChartView = nullptr;
    QChartView *swapChartView = nullptr;
    QChartView *coreChartView = nullptr;

    QLineSeries *cpuSeries = nullptr;
    QLineSeries *memorySeries = nullptr;
    QLineSeries *swapSeries = nullptr;

    QValueAxis *cpuXAxis = nullptr;
    QValueAxis *cpuYAxis = nullptr;

    QValueAxis *memoryXAxis = nullptr;
    QValueAxis *memoryYAxis = nullptr;

    QValueAxis *swapXAxis = nullptr;
    QValueAxis *swapYAxis = nullptr;

    QBarSeries *coreBarSeries = nullptr;
    QBarSet *coreBarSet = nullptr;
    QBarCategoryAxis *coreAxisX = nullptr;
    QValueAxis *coreAxisY = nullptr;

    // History
    QVector<double> cpuHistory;
    QVector<double> memoryHistory;
    QVector<double> swapHistory;

    // Latest swap readings (bytes)
    std::uint64_t swapTotal = 0;
    std::uint64_t swapUsed = 0;

    void setupUi();
    void setupCharts();
    void setupConnections();

    void updatePerformance();
    void updateSystemInformation();
    void updateSwapInformation();
    void updateDiskInformation();

    void updateChart(
        QLineSeries *series,
        const QVector<double> &history
    );

    void updateCoreChart(
        const std::vector<double> &usages
    );

    QString formatBytes(std::uint64_t bytes) const;

    bool readSwapInformation();
};

#endif
