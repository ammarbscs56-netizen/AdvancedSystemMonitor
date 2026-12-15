
#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QWidget>
#include <QVector>
#include <QString>
#include <QList>
#include <cstdint>

#include "../monitors/cpu_monitor.h"
#include "../monitors/memory_monitor.h"
#include "../monitors/disk_monitor.h"
#include "../monitors/process_monitor.h"

class QLabel;
class QProgressBar;
class QTimer;
class QTableWidget;
class QChart;
class QChartView;
class QLineSeries;
class QValueAxis;
class QFrame;
class QVBoxLayout;

class Dashboard : public QWidget
{
public:
    explicit Dashboard(QWidget *parent = nullptr);
    ~Dashboard() override = default;

private:
    CpuMonitor cpuMonitor;
    MemoryMonitor memoryMonitor;
    DiskMonitor diskMonitor;
    ProcessMonitor processMonitor;

    QTimer *refreshTimer;

    QLabel *cpuValueLabel;
    QLabel *cpuDetailLabel;
    QProgressBar *cpuProgressBar;

    QLabel *memoryValueLabel;
    QLabel *memoryDetailLabel;
    QProgressBar *memoryProgressBar;

    QLabel *diskValueLabel;
    QLabel *diskDetailLabel;
    QProgressBar *diskProgressBar;

    QLabel *processValueLabel;
    QLabel *processDetailLabel;

    QChart *cpuChart;
    QChart *memoryChart;

    QChartView *cpuChartView;
    QChartView *memoryChartView;

    QLineSeries *cpuSeries;
    QLineSeries *memorySeries;

    QValueAxis *cpuAxisX;
    QValueAxis *cpuAxisY;
    QValueAxis *memoryAxisX;
    QValueAxis *memoryAxisY;

    QVector<double> cpuHistory;
    QVector<double> memoryHistory;

    QFrame *coreContainer;
    QVBoxLayout *coreLayout;

    QList<QLabel *> coreLabels;
    QList<QProgressBar *> coreBars;

    QTableWidget *processTable;

    QLabel *uptimeLabel;
    QLabel *statusLabel;
    QLabel *lastUpdatedLabel;

    void setupUi();
    void setupCharts();
    void setupConnections();

    void refreshDashboard();
    void updateResourceCards();
    void updateCharts();
    void updateCoreUsage();
    void updateTopProcesses();
    void updateSystemStatus();

    QFrame *createResourceCard(
        const QString &title,
        const QString &description,
        QLabel **valueLabel,
        QLabel **detailLabel,
        QProgressBar **progressBar,
        const QString &accentColor,
        bool showProgress = true
    );

    QFrame *createSectionCard(const QString &title);

    QString formatBytes(std::uint64_t bytes) const;
    QString readUptime() const;

    void styleChart(QChart *chart);
};

#endif
