
#include "performance_page.h"

#include <QLabel>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QPainter>
#include <QPen>
#include <QColor>
#include <QFont>
#include <QSizePolicy>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QSysInfo>
#include <QStorageInfo>
#include <QThread>
#include <QRegularExpression>

#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QLegend>

#include <algorithm>
#include <cmath>

// --------------------------------------------------
// CONSTRUCTOR
// --------------------------------------------------

PerformancePage::PerformancePage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    setupCharts();
    setupConnections();

    updateSystemInformation();
    updatePerformance();

    refreshTimer->start();
}

// --------------------------------------------------
// FORMAT BYTES
// --------------------------------------------------

QString PerformancePage::formatBytes(std::uint64_t bytes) const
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

    return QString::number(bytes) + " B";
}

// --------------------------------------------------
// MAIN UI
// --------------------------------------------------

void PerformancePage::setupUi()
{
    setObjectName("performancePage");

    setStyleSheet(R"(
        QWidget#performancePage {
            background-color: #080b11;
            color: #edf2fa;
            font-family: "Ubuntu", "Arial";
        }

        QLabel#pageTitle {
            color: #f5f7fb;
            font-size: 27px;
            font-weight: bold;
        }

        QLabel#muted {
            color: #8995a8;
            font-size: 11px;
        }

        QLabel#systemInfo {
            color: #b8c5d7;
            font-size: 11px;
            font-weight: 600;
        }

        QFrame#metricCard {
            background-color: #111722;
            border: 1px solid #293448;
            border-radius: 11px;
        }

        QLabel#metricTitle {
            color: #9aa7ba;
            font-size: 11px;
            font-weight: bold;
        }

        QLabel#metricValue {
            color: #f4f7fc;
            font-size: 23px;
            font-weight: bold;
        }

        QLabel#metricDetail {
            color: #8794a8;
            font-size: 10px;
        }

        QFrame#chartPanel {
            background-color: #0d1119;
            border: 1px solid #293448;
            border-radius: 11px;
        }

        QLabel#panelTitle {
            color: #edf2fa;
            font-size: 14px;
            font-weight: bold;
        }

        QLabel#liveIndicator {
            color: #00d7a0;
            font-size: 10px;
            font-weight: bold;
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

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(22, 18, 22, 18);
    mainLayout->setSpacing(13);

    // ------------------------------------------------
    // HEADER
    // ------------------------------------------------

    auto *headerLayout = new QHBoxLayout();

    auto *titleLayout = new QVBoxLayout();
    titleLayout->setSpacing(3);

    auto *title = new QLabel("Performance");
    title->setObjectName("pageTitle");

    auto *subtitle = new QLabel(
        "Real-time CPU, memory and system resource monitoring"
    );
    subtitle->setObjectName("muted");

    titleLayout->addWidget(title);
    titleLayout->addWidget(subtitle);

    auto *systemLayout = new QVBoxLayout();
    systemLayout->setSpacing(5);

    systemCpuLabel = new QLabel("CPU: Detecting...");
    systemCoresLabel = new QLabel("CPU cores: --");
    systemOsLabel = new QLabel("OS: --");
    systemKernelLabel = new QLabel("Kernel: --");

    for (QLabel *label : {
             systemCpuLabel,
             systemCoresLabel,
             systemOsLabel,
             systemKernelLabel
         })
    {
        label->setObjectName("systemInfo");
        label->setAlignment(Qt::AlignRight);
    }

    systemLayout->addWidget(systemCpuLabel);
    systemLayout->addWidget(systemCoresLabel);
    systemLayout->addWidget(systemOsLabel);
    systemLayout->addWidget(systemKernelLabel);

    headerLayout->addLayout(titleLayout);
    headerLayout->addStretch();
    headerLayout->addLayout(systemLayout);

    mainLayout->addLayout(headerLayout);

    // ------------------------------------------------
    // RESOURCE SUMMARY CARDS
    // ------------------------------------------------

    auto *summaryLayout = new QGridLayout();
    summaryLayout->setSpacing(12);

    auto createMetricCard = [](
        const QString &heading,
        QLabel **valueLabel,
        QLabel **detailLabel,
        const QString &accent)
    {
        auto *card = new QFrame();
        card->setObjectName("metricCard");

        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(15, 12, 15, 12);
        layout->setSpacing(5);

        auto *headingLabel = new QLabel("●  " + heading);
        headingLabel->setObjectName("metricTitle");
        headingLabel->setStyleSheet(
            "color: " + accent + "; font-weight: bold;"
        );

        *valueLabel = new QLabel("--");
        (*valueLabel)->setObjectName("metricValue");

        *detailLabel = new QLabel("Waiting for readings");
        (*detailLabel)->setObjectName("metricDetail");

        layout->addWidget(headingLabel);
        layout->addWidget(*valueLabel);
        layout->addWidget(*detailLabel);

        return card;
    };

    summaryLayout->addWidget(
        createMetricCard(
            "CPU",
            &cpuValueLabel,
            &cpuDetailLabel,
            "#36c9e8"
        ), 0, 0
    );

    summaryLayout->addWidget(
        createMetricCard(
            "MEMORY",
            &memoryValueLabel,
            &memoryDetailLabel,
            "#36c9e8"
        ), 0, 1
    );

    summaryLayout->addWidget(
        createMetricCard(
            "SWAP",
            &swapValueLabel,
            &swapDetailLabel,
            "#f16b77"
        ), 0, 2
    );

    summaryLayout->addWidget(
        createMetricCard(
            "ROOT DISK",
            &diskValueLabel,
            &diskDetailLabel,
            "#bd72ef"
        ), 0, 3
    );

    for (int column = 0; column < 4; ++column)
        summaryLayout->setColumnStretch(column, 1);

    mainLayout->addLayout(summaryLayout);

    // ------------------------------------------------
    // CHART PANEL CREATOR
    // ------------------------------------------------

    auto createPanel = [](
        const QString &heading,
        QVBoxLayout **panelLayout)
    {
        auto *panel = new QFrame();
        panel->setObjectName("chartPanel");

        *panelLayout = new QVBoxLayout(panel);
        (*panelLayout)->setContentsMargins(12, 10, 12, 10);
        (*panelLayout)->setSpacing(7);

        auto *header = new QHBoxLayout();

        auto *titleLabel = new QLabel(heading);
        titleLabel->setObjectName("panelTitle");

        auto *liveLabel = new QLabel("● LIVE");
        liveLabel->setObjectName("liveIndicator");

        header->addWidget(titleLabel);
        header->addStretch();
        header->addWidget(liveLabel);

        (*panelLayout)->addLayout(header);

        return panel;
    };

    // ------------------------------------------------
    // CPU HISTORY PANEL
    // ------------------------------------------------

    QVBoxLayout *cpuPanelLayout = nullptr;

    auto *cpuPanel = createPanel(
        "CPU Usage",
        &cpuPanelLayout
    );

    cpuSeries = new QLineSeries();
    cpuChart = new QChart();

    cpuChart->addSeries(cpuSeries);
    cpuChart->legend()->hide();
    cpuChart->setBackgroundBrush(QColor("#0d1119"));
    cpuChart->setPlotAreaBackgroundBrush(QColor("#090d14"));
    cpuChart->setPlotAreaBackgroundVisible(true);
    cpuChart->setMargins(QMargins(4, 5, 5, 4));

    QPen cpuPen(QColor("#e56d8a"));
    cpuPen.setWidth(2);
    cpuSeries->setPen(cpuPen);

    cpuXAxis = new QValueAxis();
    cpuXAxis->setRange(0, 59);
    cpuXAxis->setLabelsColor(QColor("#8995a8"));
    cpuXAxis->setGridLineColor(QColor("#242d3a"));
    cpuXAxis->setLabelsVisible(false);
    cpuXAxis->setTickCount(7);

    cpuYAxis = new QValueAxis();
    cpuYAxis->setRange(0, 100);
    cpuYAxis->setLabelsColor(QColor("#8995a8"));
    cpuYAxis->setGridLineColor(QColor("#242d3a"));
    cpuYAxis->setLabelFormat("%.0f%%");
    cpuYAxis->setTickCount(6);

    cpuChart->addAxis(cpuXAxis, Qt::AlignBottom);
    cpuChart->addAxis(cpuYAxis, Qt::AlignLeft);

    cpuSeries->attachAxis(cpuXAxis);
    cpuSeries->attachAxis(cpuYAxis);

    cpuChartView = new QChartView(cpuChart);
    cpuChartView->setRenderHint(QPainter::Antialiasing);
    cpuChartView->setMinimumHeight(215);
    cpuChartView->setFrameShape(QFrame::NoFrame);

    cpuPanelLayout->addWidget(cpuChartView);

    // ------------------------------------------------
    // CPU CORE PANEL
    // ------------------------------------------------

    QVBoxLayout *corePanelLayout = nullptr;

    auto *corePanel = createPanel(
        "CPU Threads",
        &corePanelLayout
    );

    coreBarSeries = new QBarSeries();
    coreBarSet = new QBarSet("Usage");

    *coreBarSet << 0.0;
    coreBarSeries->append(coreBarSet);

    coreChart = new QChart();
    coreChart->addSeries(coreBarSeries);
    coreChart->legend()->hide();
    coreChart->setBackgroundBrush(QColor("#0d1119"));
    coreChart->setPlotAreaBackgroundBrush(QColor("#090d14"));
    coreChart->setPlotAreaBackgroundVisible(true);
    coreChart->setMargins(QMargins(4, 5, 5, 4));

    coreAxisX = new QBarCategoryAxis();
    coreAxisX->setLabelsColor(QColor("#a6b0c0"));
    coreAxisX->setGridLineColor(QColor("#242d3a"));

    coreAxisY = new QValueAxis();
    coreAxisY->setRange(0, 100);
    coreAxisY->setLabelsColor(QColor("#a6b0c0"));
    coreAxisY->setGridLineColor(QColor("#303947"));
    coreAxisY->setLabelFormat("%.0f%%");
    coreAxisY->setTickCount(6);

    coreChart->addAxis(coreAxisX, Qt::AlignBottom);
    coreChart->addAxis(coreAxisY, Qt::AlignLeft);

    coreBarSeries->attachAxis(coreAxisX);
    coreBarSeries->attachAxis(coreAxisY);

    coreChartView = new QChartView(coreChart);
    coreChartView->setRenderHint(QPainter::Antialiasing);
    coreChartView->setMinimumHeight(215);
    coreChartView->setFrameShape(QFrame::NoFrame);

    corePanelLayout->addWidget(coreChartView);

    // ------------------------------------------------
    // MEMORY HISTORY PANEL
    // ------------------------------------------------

    QVBoxLayout *memoryPanelLayout = nullptr;

    auto *memoryPanel = createPanel(
        "RAM Usage",
        &memoryPanelLayout
    );

    memorySeries = new QLineSeries();
    memoryChart = new QChart();

    memoryChart->addSeries(memorySeries);
    memoryChart->legend()->hide();
    memoryChart->setBackgroundBrush(QColor("#0d1119"));
    memoryChart->setPlotAreaBackgroundBrush(QColor("#090d14"));
    memoryChart->setPlotAreaBackgroundVisible(true);
    memoryChart->setMargins(QMargins(4, 5, 5, 4));

    QPen memoryPen(QColor("#25b8c5"));
    memoryPen.setWidth(2);
    memorySeries->setPen(memoryPen);

    memoryXAxis = new QValueAxis();
    memoryXAxis->setRange(0, 59);
    memoryXAxis->setLabelsColor(QColor("#8995a8"));
    memoryXAxis->setGridLineColor(QColor("#242d3a"));
    memoryXAxis->setLabelsVisible(false);
    memoryXAxis->setTickCount(7);

    memoryYAxis = new QValueAxis();
    memoryYAxis->setRange(0, 100);
    memoryYAxis->setLabelsColor(QColor("#8995a8"));
    memoryYAxis->setGridLineColor(QColor("#242d3a"));
    memoryYAxis->setLabelFormat("%.0f%%");
    memoryYAxis->setTickCount(6);

    memoryChart->addAxis(memoryXAxis, Qt::AlignBottom);
    memoryChart->addAxis(memoryYAxis, Qt::AlignLeft);

    memorySeries->attachAxis(memoryXAxis);
    memorySeries->attachAxis(memoryYAxis);

    memoryChartView = new QChartView(memoryChart);
    memoryChartView->setRenderHint(QPainter::Antialiasing);
    memoryChartView->setMinimumHeight(215);
    memoryChartView->setFrameShape(QFrame::NoFrame);

    memoryPanelLayout->addWidget(memoryChartView);

    // ------------------------------------------------
    // SWAP HISTORY PANEL
    // ------------------------------------------------

    QVBoxLayout *swapPanelLayout = nullptr;

    auto *swapPanel = createPanel(
        "SWAP Usage",
        &swapPanelLayout
    );

    swapSeries = new QLineSeries();
    swapChart = new QChart();

    swapChart->addSeries(swapSeries);
    swapChart->legend()->hide();
    swapChart->setBackgroundBrush(QColor("#0d1119"));
    swapChart->setPlotAreaBackgroundBrush(QColor("#090d14"));
    swapChart->setPlotAreaBackgroundVisible(true);
    swapChart->setMargins(QMargins(4, 5, 5, 4));

    QPen swapPen(QColor("#438bc8"));
    swapPen.setWidth(2);
    swapSeries->setPen(swapPen);

    swapXAxis = new QValueAxis();
    swapXAxis->setRange(0, 59);
    swapXAxis->setLabelsColor(QColor("#8995a8"));
    swapXAxis->setGridLineColor(QColor("#242d3a"));
    swapXAxis->setLabelsVisible(false);
    swapXAxis->setTickCount(7);

    swapYAxis = new QValueAxis();
    swapYAxis->setRange(0, 100);
    swapYAxis->setLabelsColor(QColor("#8995a8"));
    swapYAxis->setGridLineColor(QColor("#242d3a"));
    swapYAxis->setLabelFormat("%.0f%%");
    swapYAxis->setTickCount(6);

    swapChart->addAxis(swapXAxis, Qt::AlignBottom);
    swapChart->addAxis(swapYAxis, Qt::AlignLeft);

    swapSeries->attachAxis(swapXAxis);
    swapSeries->attachAxis(swapYAxis);

    swapChartView = new QChartView(swapChart);
    swapChartView->setRenderHint(QPainter::Antialiasing);
    swapChartView->setMinimumHeight(215);
    swapChartView->setFrameShape(QFrame::NoFrame);

    swapPanelLayout->addWidget(swapChartView);

    // ------------------------------------------------
    // CHART GRID
    // ------------------------------------------------

    auto *chartsLayout = new QGridLayout();
    chartsLayout->setSpacing(12);

    chartsLayout->addWidget(cpuPanel, 0, 0);
    chartsLayout->addWidget(corePanel, 0, 1);
    chartsLayout->addWidget(memoryPanel, 1, 0);
    chartsLayout->addWidget(swapPanel, 1, 1);

    chartsLayout->setColumnStretch(0, 3);
    chartsLayout->setColumnStretch(1, 2);
    chartsLayout->setRowStretch(0, 1);
    chartsLayout->setRowStretch(1, 1);

    mainLayout->addLayout(chartsLayout, 1);

    // ------------------------------------------------
    // FOOTER
    // ------------------------------------------------

    auto *footerLayout = new QHBoxLayout();

    auto *footerText = new QLabel(
        "System performance data collected from Linux /proc."
    );
    footerText->setObjectName("muted");

    auto *updatedLabel = new QLabel("Updating...");
    updatedLabel->setObjectName("muted");
    updatedLabel->setObjectName("performanceUpdatedLabel");

    footerLayout->addWidget(footerText);
    footerLayout->addStretch();
    footerLayout->addWidget(updatedLabel);

    mainLayout->addLayout(footerLayout);

    // Timer
    refreshTimer = new QTimer(this);
    refreshTimer->setInterval(1000);
}

// --------------------------------------------------
// CHART HISTORY INITIALIZATION
// --------------------------------------------------

void PerformancePage::setupCharts()
{
    cpuHistory.fill(0.0, 60);
    memoryHistory.fill(0.0, 60);
    swapHistory.fill(0.0, 60);
}

// --------------------------------------------------
// CONNECTIONS
// --------------------------------------------------

void PerformancePage::setupConnections()
{
    connect(
        refreshTimer,
        &QTimer::timeout,
        this,
        &PerformancePage::updatePerformance
    );
}

// --------------------------------------------------
// UPDATE CHART DATA
// --------------------------------------------------

void PerformancePage::updateChart(
    QLineSeries *series,
    const QVector<double> &history)
{
    if (!series)
        return;

    series->clear();

    for (int i = 0; i < history.size(); ++i)
        series->append(i, history[i]);
}

// --------------------------------------------------
// SYSTEM INFORMATION
// --------------------------------------------------

void PerformancePage::updateSystemInformation()
{
    QString cpuModel = "Unknown CPU";

    QFile cpuInfo("/proc/cpuinfo");

    if (cpuInfo.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream stream(&cpuInfo);

        while (!stream.atEnd())
        {
            const QString line = stream.readLine();

            if (line.startsWith("model name"))
            {
                const int separator = line.indexOf(':');

                if (separator >= 0)
                    cpuModel = line.mid(separator + 1).trimmed();

                break;
            }
        }
    }

    const int cores = QThread::idealThreadCount();

    systemCpuLabel->setText("CPU: " + cpuModel);
    systemCoresLabel->setText(
        "Logical CPUs: " + QString::number(qMax(cores, 1))
    );

    systemOsLabel->setText(
        "OS: " + QSysInfo::prettyProductName()
    );

    systemKernelLabel->setText(
        "Kernel: " + QSysInfo::kernelVersion()
    );
}

// --------------------------------------------------
// READ SWAP INFORMATION
// --------------------------------------------------

bool PerformancePage::readSwapInformation()
{
    QFile file("/proc/meminfo");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    std::uint64_t newTotal = 0;
    std::uint64_t newFree = 0;

    QTextStream stream(&file);

    while (!stream.atEnd())
    {
        const QString line = stream.readLine();

        if (line.startsWith("SwapTotal:"))
        {
            const QStringList parts =
                line.split(QRegularExpression("\\s+"),
                           Qt::SkipEmptyParts);

            if (parts.size() >= 2)
                newTotal = parts[1].toULongLong() * 1024ULL;
        }
        else if (line.startsWith("SwapFree:"))
        {
            const QStringList parts =
                line.split(QRegularExpression("\\s+"),
                           Qt::SkipEmptyParts);

            if (parts.size() >= 2)
                newFree = parts[1].toULongLong() * 1024ULL;
        }
    }

    if (newFree > newTotal)
        return false;

    swapTotal = newTotal;
    swapUsed = newTotal - newFree;

    return true;
}

// --------------------------------------------------
// UPDATE DISK INFORMATION
// --------------------------------------------------

void PerformancePage::updateDiskInformation()
{
    QStorageInfo storage("/");
    storage.refresh();

    if (!storage.isValid() || !storage.isReady())
    {
        diskValueLabel->setText("Unavailable");
        diskDetailLabel->setText("Root filesystem unavailable");
        return;
    }

    const std::uint64_t total =
        static_cast<std::uint64_t>(storage.bytesTotal());

    const std::uint64_t available =
        static_cast<std::uint64_t>(storage.bytesAvailable());

    const std::uint64_t used =
        total > available ? total - available : 0;

    const double percentage =
        total > 0
            ? 100.0 * static_cast<double>(used) /
                  static_cast<double>(total)
            : 0.0;

    diskValueLabel->setText(
        QString::number(percentage, 'f', 1) + "%"
    );

    diskDetailLabel->setText(
        formatBytes(used) + " used / " + formatBytes(total)
    );
}

// --------------------------------------------------
// UPDATE CPU CORE CHART
// --------------------------------------------------

void PerformancePage::updateCoreChart(
    const std::vector<double> &usages)
{
    if (!coreBarSet || !coreAxisX)
        return;

    coreBarSet->remove(0, coreBarSet->count());

    QStringList categories;

    for (std::size_t i = 0; i < usages.size(); ++i)
    {
        const double usage =
            std::clamp(usages[i], 0.0, 100.0);

        *coreBarSet << usage;

        categories << QString("CPU %1").arg(i + 1);
    }

    if (categories.isEmpty())
    {
        *coreBarSet << 0.0;
        categories << "CPU";
    }

    coreAxisX->clear();
    coreAxisX->append(categories);
}

// --------------------------------------------------
// UPDATE PERFORMANCE
// --------------------------------------------------

void PerformancePage::updatePerformance()
{
    cpuMonitor.update();
    memoryMonitor.update();

    // CPU
    const double cpuUsage = std::clamp(
        cpuMonitor.getOverallUsage(),
        0.0,
        100.0
    );

    cpuValueLabel->setText(
        QString::number(cpuUsage, 'f', 1) + "%"
    );

    cpuDetailLabel->setText(
        cpuUsage >= 80.0
            ? "High CPU utilization"
            : "Current processor usage"
    );

    // MEMORY
    const double memoryUsage = std::clamp(
        memoryMonitor.getUsagePercentage(),
        0.0,
        100.0
    );

    const std::uint64_t memoryUsed =
        memoryMonitor.getUsedMemory() * 1024ULL;

    const std::uint64_t memoryTotal =
        memoryMonitor.getTotalMemory() * 1024ULL;

    memoryValueLabel->setText(
        QString::number(memoryUsage, 'f', 1) + "%"
    );

    memoryDetailLabel->setText(
        formatBytes(memoryUsed) + " / " +
        formatBytes(memoryTotal)
    );

    // SWAP
    if (readSwapInformation())
    {
        const double swapPercentage =
            swapTotal > 0
                ? 100.0 * static_cast<double>(swapUsed) /
                      static_cast<double>(swapTotal)
                : 0.0;

        swapValueLabel->setText(
            QString::number(swapPercentage, 'f', 1) + "%"
        );

        swapDetailLabel->setText(
            formatBytes(swapUsed) + " / " +
            formatBytes(swapTotal)
        );

        if (!swapHistory.isEmpty())
            swapHistory.removeFirst();

        swapHistory.append(swapPercentage);
    }
    else
    {
        swapValueLabel->setText("Unavailable");
        swapDetailLabel->setText("Unable to read swap information");

        if (!swapHistory.isEmpty())
            swapHistory.removeFirst();

        swapHistory.append(0.0);
    }

    // DISK
    updateDiskInformation();

    // HISTORIES
    if (!cpuHistory.isEmpty())
        cpuHistory.removeFirst();

    cpuHistory.append(cpuUsage);

    if (!memoryHistory.isEmpty())
        memoryHistory.removeFirst();

    memoryHistory.append(memoryUsage);

    // CHARTS
    updateChart(cpuSeries, cpuHistory);
    updateChart(memorySeries, memoryHistory);
    updateChart(swapSeries, swapHistory);

    updateCoreChart(cpuMonitor.getCoreUsages());

    // Footer
    QLabel *updatedLabel =
        findChild<QLabel *>("performanceUpdatedLabel");

    if (updatedLabel)
    {
        updatedLabel->setText(
            "Updated " +
            QDateTime::currentDateTime().toString("HH:mm:ss")
        );
    }
}
