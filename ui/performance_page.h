
#ifndef PERFORMANCE_PAGE_H
#define PERFORMANCE_PAGE_H

#include <QWidget>
#include <QVector>
#include <vector>

#include "../monitors/cpu_monitor.h"
#include "../monitors/memory_monitor.h"

class QLabel;
class QProgressBar;
class QTimer;
class QGridLayout;

class QChart;
class QChartView;
class QLineSeries;
class QValueAxis;

class PerformancePage : public QWidget
{
public:
    explicit PerformancePage(QWidget *parent = nullptr);

private:
    // Monitoring modules
    CpuMonitor cpuMonitor;
    MemoryMonitor memoryMonitor;

    // Usage labels
    QLabel *cpuValueLabel;
    QLabel *memoryValueLabel;

    // Charts
    QChart *cpuChart;
    QChart *memoryChart;

    QChartView *cpuChartView;
    QChartView *memoryChartView;

    QLineSeries *cpuSeries;
    QLineSeries *memorySeries;

    // Chart axes
    QValueAxis *cpuXAxis;
    QValueAxis *cpuYAxis;

    QValueAxis *memoryXAxis;
    QValueAxis *memoryYAxis;

    // CPU core visualization
    QWidget *coreContainer;
    QGridLayout *coreLayout;

    QVector<QProgressBar *> coreBars;
    QVector<QLabel *> coreLabels;

    // Historical readings
    QVector<double> cpuHistory;
    QVector<double> memoryHistory;

    // Automatic refresh
    QTimer *refreshTimer;

    void setupUi();
    void setupCharts();
    void setupConnections();

    void updatePerformance();

    void updateCoreBars(
        const std::vector<double> &usages
    );

    void updateChart(
        QLineSeries *series,
        const QVector<double> &history
    );
};

#endif
