
#include "process_page.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QMessageBox>
#include <QAbstractItemView>
#include <QVariant>
#include <QFrame>

#include <algorithm>

// Numeric table item for correct numerical sorting
class NumericTableWidgetItem : public QTableWidgetItem
{
public:
    explicit NumericTableWidgetItem(const QString &text)
        : QTableWidgetItem(text)
    {
    }

    bool operator<(const QTableWidgetItem &other) const override
    {
        return data(Qt::UserRole).toDouble()
             < other.data(Qt::UserRole).toDouble();
    }
};

// Constructor
ProcessPage::ProcessPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    setupConnections();

    updateProcesses();

    refreshTimer->start();
}

// Setup interface
void ProcessPage::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    mainLayout->setContentsMargins(25, 22, 25, 22);
    mainLayout->setSpacing(18);

    // Page heading
    QHBoxLayout *headingLayout = new QHBoxLayout();

    QVBoxLayout *headingText = new QVBoxLayout();

    titleLabel = new QLabel("Running Processes");

    titleLabel->setStyleSheet(
        "font-size: 28px;"
        "font-weight: bold;"
        "color: #f1f5fb;"
    );

    QLabel *subtitle = new QLabel(
        "Monitor and manage running Linux processes"
    );

    subtitle->setStyleSheet(
        "font-size: 13px;"
        "color: #9aadc2;"
    );

    headingText->addWidget(titleLabel);
    headingText->addWidget(subtitle);

    countLabel = new QLabel("Processes: 0");

    countLabel->setStyleSheet(
        "font-size: 14px;"
        "font-weight: bold;"
        "color: #38bdf8;"
        "background-color: #142b42;"
        "border-radius: 8px;"
        "padding: 10px;"
    );

    headingLayout->addLayout(headingText);
    headingLayout->addStretch();
    headingLayout->addWidget(countLabel);

    mainLayout->addLayout(headingLayout);

    // Search and action toolbar
    QHBoxLayout *toolbar = new QHBoxLayout();

    searchInput = new QLineEdit();

    searchInput->setPlaceholderText(
        "Search by process name or PID..."
    );

    searchInput->setMinimumHeight(42);

    refreshButton = new QPushButton("Refresh");
    refreshButton->setMinimumHeight(42);

    terminateButton = new QPushButton("Terminate Selected");
    terminateButton->setMinimumHeight(42);

    toolbar->addWidget(searchInput, 1);
    toolbar->addWidget(refreshButton);
    toolbar->addWidget(terminateButton);

    mainLayout->addLayout(toolbar);

    // Process table
    processTable = new QTableWidget(this);

    processTable->setColumnCount(5);

    processTable->setHorizontalHeaderLabels({
        "PID",
        "Process Name",
        "State",
        "CPU Usage (%)",
        "Memory (MB)"
    });

    processTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );

    processTable->setSelectionMode(
        QAbstractItemView::SingleSelection
    );

    processTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    processTable->setAlternatingRowColors(true);

    processTable->verticalHeader()->setVisible(false);

    processTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    processTable->setShowGrid(false);
    processTable->setMinimumHeight(400);

    processTable->setStyleSheet(R"(
        QTableWidget {
            background-color: #101e30;
            alternate-background-color: #142438;
            color: #e5edf7;
            border: 1px solid #293d55;
            border-radius: 10px;
            gridline-color: #26374b;
            selection-background-color: #075da8;
            selection-color: white;
            font-size: 13px;
        }

        QHeaderView::section {
            background-color: #1c3047;
            color: #eaf2fc;
            padding: 12px;
            border: none;
            border-bottom: 1px solid #344b64;
            font-weight: bold;
        }

        QTableWidget::item {
            padding: 7px;
        }
    )");

    mainLayout->addWidget(processTable, 1);

    // Footer
    QLabel *footer = new QLabel(
        "Process information is collected from the Linux /proc filesystem."
    );

    footer->setStyleSheet(
        "color: #8297ae;"
        "font-size: 12px;"
    );

    mainLayout->addWidget(footer);

    // Button styles
    refreshButton->setStyleSheet(R"(
        QPushButton {
            background-color: #1d3a56;
            color: white;
            border: 1px solid #31516e;
            border-radius: 7px;
            padding: 9px 16px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #285174;
        }
    )");

    terminateButton->setStyleSheet(R"(
        QPushButton {
            background-color: #a83242;
            color: white;
            border: none;
            border-radius: 7px;
            padding: 9px 16px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #c44252;
        }
    )");

    searchInput->setStyleSheet(R"(
        QLineEdit {
            background-color: #142438;
            color: white;
            border: 1px solid #344b64;
            border-radius: 7px;
            padding: 9px 12px;
            font-size: 13px;
        }

        QLineEdit:focus {
            border: 1px solid #079bea;
        }
    )");

    // Initial sorting: highest CPU usage first
    processTable->setSortingEnabled(true);
    processTable->sortItems(3, Qt::DescendingOrder);

    // Automatic refresh
    refreshTimer = new QTimer(this);
    refreshTimer->setInterval(1500);
}

// Connect interface events
void ProcessPage::setupConnections()
{
    connect(
        refreshButton,
        &QPushButton::clicked,
        this,
        &ProcessPage::updateProcesses
    );

    connect(
        searchInput,
        &QLineEdit::textChanged,
        this,
        &ProcessPage::filterProcesses
    );

    connect(
        terminateButton,
        &QPushButton::clicked,
        this,
        &ProcessPage::terminateSelectedProcess
    );

    connect(
        refreshTimer,
        &QTimer::timeout,
        this,
        &ProcessPage::updateProcesses
    );
}

// Update process information
void ProcessPage::updateProcesses()
{
    processMonitor.update();

    auto processes = processMonitor.getProcesses();

    // Preserve current sorting selection
    int sortColumn =
        processTable->horizontalHeader()->sortIndicatorSection();

    Qt::SortOrder sortOrder =
        processTable->horizontalHeader()->sortIndicatorOrder();

    processTable->setSortingEnabled(false);
    processTable->setRowCount(0);

    for (const ProcessInfo &process : processes)
    {
        int row = processTable->rowCount();

        processTable->insertRow(row);

        QString pid = QString::number(process.pid);

        QString name =
            QString::fromStdString(process.name);

        QString state =
            QString(QChar(process.state));

        double memoryMB =
            process.memoryUsage / 1024.0;

        auto *pidItem =
            new NumericTableWidgetItem(pid);

        auto *nameItem =
            new QTableWidgetItem(name);

        auto *stateItem =
            new QTableWidgetItem(state);

        auto *cpuItem =
            new NumericTableWidgetItem(
                QString::number(process.cpuUsage, 'f', 1)
            );

        auto *memoryItem =
            new NumericTableWidgetItem(
                QString::number(memoryMB, 'f', 2)
            );

        // Numeric values for sorting
        pidItem->setData(
            Qt::UserRole,
            QVariant::fromValue(static_cast<qlonglong>(process.pid))
        );

        cpuItem->setData(
            Qt::UserRole,
            process.cpuUsage
        );

        memoryItem->setData(
            Qt::UserRole,
            memoryMB
        );

        processTable->setItem(row, 0, pidItem);
        processTable->setItem(row, 1, nameItem);
        processTable->setItem(row, 2, stateItem);
        processTable->setItem(row, 3, cpuItem);
        processTable->setItem(row, 4, memoryItem);
    }

    processTable->setSortingEnabled(true);

    // Restore sorting after refresh
    if (sortColumn >= 0 && sortColumn < processTable->columnCount())
    {
        processTable->sortItems(sortColumn, sortOrder);
    }

    countLabel->setText(
        QString("Processes: %1").arg(processes.size())
    );

    filterProcesses();
}

// Search by PID or process name
void ProcessPage::filterProcesses()
{
    QString searchText = searchInput->text().trimmed();

    for (int row = 0; row < processTable->rowCount(); ++row)
    {
        QString pid =
            processTable->item(row, 0)->text();

        QString name =
            processTable->item(row, 1)->text();

        bool matches =
            pid.contains(searchText, Qt::CaseInsensitive) ||
            name.contains(searchText, Qt::CaseInsensitive);

        processTable->setRowHidden(row, !matches);
    }
}

// Terminate selected process safely
void ProcessPage::terminateSelectedProcess()
{
    int row = processTable->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(
            this,
            "No Process Selected",
            "Please select a process from the table first."
        );

        return;
    }

    bool validPid = false;

    long selectedPid =
        processTable->item(row, 0)->text().toLong(&validPid);

    if (!validPid || selectedPid <= 1)
    {
        QMessageBox::warning(
            this,
            "Invalid Process",
            "This process cannot be selected for termination."
        );

        return;
    }

    pid_t pid = static_cast<pid_t>(selectedPid);

    QString processName =
        processTable->item(row, 1)->text();

    QMessageBox::StandardButton confirmation =
        QMessageBox::question(
            this,
            "Confirm Termination",

            QString(
                "Send a graceful termination request to:\n\n"
                "Process: %1\n"
                "PID: %2\n\n"
                "Only processes owned by your current user "
                "can be managed."
            ).arg(processName).arg(pid),

            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
        );

    if (confirmation != QMessageBox::Yes)
        return;

    if (processManager.terminateProcess(pid))
    {
        QMessageBox::information(
            this,
            "Termination Requested",
            "The graceful termination request was sent.\n"
            "The process may take a moment to exit."
        );

        updateProcesses();
    }
    else
    {
        QMessageBox::warning(
            this,
            "Termination Failed",
            QString::fromStdString(
                processManager.getLastError()
            )
        );
    }
}
