
#include "performance_page.h"

#include <QLabel>
#include <QProgressBar>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QFrame>
#include <QPen>
#include <QColor>
#include <QPainter>
#include <QLayoutItem>

#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QLegend>

#include <algorithm>
#include <cmath>

// Constructor
PerformancePage::PerformancePage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    setupCharts();
    setupConnections();

    updatePerformance();

    refreshTimer->start();
}

// Build interface
void PerformancePage::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    mainLayout->setContentsMargins(25, 22, 25, 22);
    mainLayout->setSpacing(14);

    // Heading
    QLabel *title = new QLabel("Performance");

    title->setStyleSheet(
        "font-size: 28px;"
        "font-weight: bold;"
        "color: #f1f5fb;"
    );

    QLabel *subtitle = new QLabel(
        "Live CPU and memory performance monitoring"
    );

    subtitle->setStyleSheet(
        "font-size: 13px;"
        "color: #9aadc2;"
    );

    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    // Current usage cards
    QHBoxLayout *summaryLayout = new QHBoxLayout();

    QGroupBox *cpuSummary = new QGroupBox("CPU Usage");

    QVBoxLayout *cpuSummaryLayout =
        new QVBoxLayout(cpuSummary);

    cpuValueLabel = new QLabel("0.0%");

    cpuValueLabel->setStyleSheet(
        "font-size: 27px;"
        "font-weight: bold;"
        "color: #08a9ff;"
    );

    cpuSummaryLayout->addWidget(cpuValueLabel);

    QGroupBox *memorySummary =
        new QGroupBox("Memory Usage");

    QVBoxLayout *memorySummaryLayout =
        new QVBoxLayout(memorySummary);

    memoryValueLabel = new QLabel("0.0%");

    memoryValueLabel->setStyleSheet(
        "font-size: 27px;"
        "font-weight: bold;"
        "color: #b46aff;"
    );

    memorySummaryLayout->addWidget(memoryValueLabel);

    summaryLayout->addWidget(cpuSummary);
    summaryLayout->addWidget(memorySummary);

    mainLayout->addLayout(summaryLayout);

    // Charts layout
    QGridLayout *chartsLayout = new QGridLayout();

    chartsLayout->setSpacing(14);

    // CPU chart panel
    QGroupBox *cpuChartPanel =
        new QGroupBox("CPU Usage - Last 60 Seconds");

    QVBoxLayout *cpuPanelLayout =
        new QVBoxLayout(cpuChartPanel);

    cpuSeries = new QLineSeries();

    cpuChart = new QChart();

    cpuChart->addSeries(cpuSeries);
    cpuChart->legend()->hide();

    cpuChart->setBackgroundBrush(QColor("#142235"));
    cpuChart->setPlotAreaBackgroundBrush(QColor("#101e30"));
    cpuChart->setPlotAreaBackgroundVisible(true);

    cpuXAxis = new QValueAxis();

    cpuXAxis->setRange(0, 59);
    cpuXAxis->setLabelsColor(QColor("#a6b6ca"));
    cpuXAxis->setGridLineColor(QColor("#293d55"));
    cpuXAxis->setLabelFormat("%d");

    cpuYAxis = new QValueAxis();

    cpuYAxis->setRange(0, 100);
    cpuYAxis->setLabelsColor(QColor("#a6b6ca"));
    cpuYAxis->setGridLineColor(QColor("#293d55"));
    cpuYAxis->setLabelFormat("%.0f%%");

    cpuChart->addAxis(cpuXAxis, Qt::AlignBottom);
    cpuChart->addAxis(cpuYAxis, Qt::AlignLeft);

    cpuSeries->attachAxis(cpuXAxis);
    cpuSeries->attachAxis(cpuYAxis);

    QPen cpuPen(QColor("#08a9ff"));

    cpuPen.setWidth(3);

    cpuSeries->setPen(cpuPen);

    cpuChartView = new QChartView(cpuChart);

    cpuChartView->setRenderHint(QPainter::Antialiasing);
    cpuChartView->setMinimumHeight(240);

    cpuPanelLayout->addWidget(cpuChartView);

    // Memory chart panel
    QGroupBox *memoryChartPanel =
        new QGroupBox("Memory Usage - Last 60 Seconds");

    QVBoxLayout *memoryPanelLayout =
        new QVBoxLayout(memoryChartPanel);

    memorySeries = new QLineSeries();

    memoryChart = new QChart();

    memoryChart->addSeries(memorySeries);
    memoryChart->legend()->hide();

    memoryChart->setBackgroundBrush(QColor("#142235"));
    memoryChart->setPlotAreaBackgroundBrush(QColor("#101e30"));
    memoryChart->setPlotAreaBackgroundVisible(true);

    memoryXAxis = new QValueAxis();

    memoryXAxis->setRange(0, 59);
    memoryXAxis->setLabelsColor(QColor("#a6b6ca"));
    memoryXAxis->setGridLineColor(QColor("#293d55"));
    memoryXAxis->setLabelFormat("%d");

    memoryYAxis = new QValueAxis();

    memoryYAxis->setRange(0, 100);
    memoryYAxis->setLabelsColor(QColor("#a6b6ca"));
    memoryYAxis->setGridLineColor(QColor("#293d55"));
    memoryYAxis->setLabelFormat("%.0f%%");

    memoryChart->addAxis(memoryXAxis, Qt::AlignBottom);
    memoryChart->addAxis(memoryYAxis, Qt::AlignLeft);

    memorySeries->attachAxis(memoryXAxis);
    memorySeries->attachAxis(memoryYAxis);

    QPen memoryPen(QColor("#b46aff"));

    memoryPen.setWidth(3);

    memorySeries->setPen(memoryPen);

    memoryChartView = new QChartView(memoryChart);

    memoryChartView->setRenderHint(QPainter::Antialiasing);
    memoryChartView->setMinimumHeight(240);

    memoryPanelLayout->addWidget(memoryChartView);

    chartsLayout->addWidget(cpuChartPanel, 0, 0);
    chartsLayout->addWidget(memoryChartPanel, 0, 1);

    chartsLayout->setColumnStretch(0, 1);
    chartsLayout->setColumnStretch(1, 1);

    mainLayout->addLayout(chartsLayout);

    // CPU core section
    QGroupBox *coreGroup =
        new QGroupBox("CPU Per-Core Usage");

    coreContainer = new QWidget();

    coreLayout = new QGridLayout(coreContainer);

    coreLayout->setSpacing(12);

    QVBoxLayout *coreGroupLayout =
        new QVBoxLayout(coreGroup);

    coreGroupLayout->addWidget(coreContainer);

    mainLayout->addWidget(coreGroup);

    mainLayout->addStretch();

    // Refresh timer
    refreshTimer = new QTimer(this);

    refreshTimer->setInterval(1000);

    // Styling
    setStyleSheet(R"(
        QGroupBox {
            color: #e8eef7;
            background-color: #142235;
            border: 1px solid #293d55;
            border-radius: 10px;
            margin-top: 12px;
            padding: 12px;
            font-size: 14px;
            font-weight: bold;
        }

        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 5px;
        }

        QProgressBar {
            background-color: #26374b;
            color: white;
            border: none;
            border-radius: 5px;
            text-align: center;
            min-height: 13px;
        }

        QProgressBar::chunk {
            background-color: #08a9ff;
            border-radius: 5px;
        }
    )");
}

// Initialize chart history
void PerformancePage::setupCharts()
{
    cpuHistory.fill(0.0, 60);
    memoryHistory.fill(0.0, 60);
}

// Connect timer
void PerformancePage::setupConnections()
{
    connect(
        refreshTimer,
        &QTimer::timeout,
        this,
        &PerformancePage::updatePerformance
    );
}

// Update chart data
void PerformancePage::updateChart(
    QLineSeries *series,
    const QVector<double> &history)
{
    series->clear();

    for (int i = 0; i < history.size(); ++i)
    {
        series->append(i, history[i]);
    }
}

// Update individual CPU cores
void PerformancePage::updateCoreBars(
    const std::vector<double> &usages)
{
    if (coreBars.size() != static_cast<qsizetype>(usages.size()))
    {
        while (QLayoutItem *item = coreLayout->takeAt(0))
        {
            if (item->widget())
            {
                delete item->widget();
            }

            delete item;
        }

        coreBars.clear();
        coreLabels.clear();

        for (int i = 0; i < static_cast<int>(usages.size()); ++i)
        {
            QFrame *coreCard = new QFrame();

            coreCard->setStyleSheet(
                "QFrame {"
                "background-color: #101e30;"
                "border: 1px solid #293d55;"
                "border-radius: 8px;"
                "}"
            );

            QVBoxLayout *cardLayout =
                new QVBoxLayout(coreCard);

            cardLayout->setContentsMargins(10, 8, 10, 8);

            QLabel *label = new QLabel(
                QString("Core %1: 0.0%").arg(i)
            );

            label->setStyleSheet(
                "color: #dce7f4;"
                "font-size: 12px;"
                "border: none;"
                "background: transparent;"
            );

            QProgressBar *bar = new QProgressBar();

            bar->setRange(0, 100);
            bar->setValue(0);
            bar->setTextVisible(false);
            bar->setFixedHeight(12);

            cardLayout->addWidget(label);
            cardLayout->addWidget(bar);

            coreLayout->addWidget(
                coreCard,
                i / 4,
                i % 4
            );

            coreLabels.append(label);
            coreBars.append(bar);
        }
    }

    for (int i = 0; i < static_cast<int>(usages.size()); ++i)
    {
        double usage = std::clamp(usages[i], 0.0, 100.0);

        coreLabels[i]->setText(
            QString("Core %1: %2%")
                .arg(i)
                .arg(usage, 0, 'f', 1)
        );

        coreBars[i]->setValue(
            static_cast<int>(std::round(usage))
        );
    }
}

// Refresh performance information
void PerformancePage::updatePerformance()
{
    cpuMonitor.update();
    memoryMonitor.update();

    // CPU usage
    double cpuUsage = std::clamp(
        cpuMonitor.getOverallUsage(),
        0.0,
        100.0
    );

    cpuValueLabel->setText(
        QString::number(cpuUsage, 'f', 1) + "%"
    );

    // Memory usage
    double memoryUsage = std::clamp(
        memoryMonitor.getUsagePercentage(),
        0.0,
        100.0
    );

    memoryValueLabel->setText(
        QString::number(memoryUsage, 'f', 1) + "%"
    );

    // Maintain 60 readings
    cpuHistory.removeFirst();
    cpuHistory.append(cpuUsage);

    memoryHistory.removeFirst();
    memoryHistory.append(memoryUsage);

    updateChart(cpuSeries, cpuHistory);
    updateChart(memorySeries, memoryHistory);

    // CPU core usage
    updateCoreBars(cpuMonitor.getCoreUsages());
}
