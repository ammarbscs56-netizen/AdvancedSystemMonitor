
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
#include <QItemSelectionModel>
#include <QBrush>
#include <QColor>

#include <unistd.h>
#include <pwd.h>
#include <sys/types.h>

#include <algorithm>

// --------------------------------------------------
// NUMERIC TABLE ITEM
// --------------------------------------------------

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

// --------------------------------------------------
// HELPER: GET USERNAME FROM UID
// --------------------------------------------------

static QString getUsername(uid_t uid)
{
    if (uid == getuid())
        return "You";

    struct passwd *userInfo = getpwuid(uid);

    if (userInfo && userInfo->pw_name)
        return QString::fromLocal8Bit(userInfo->pw_name);

    return QString("UID %1").arg(static_cast<unsigned long>(uid));
}

// --------------------------------------------------
// CONSTRUCTOR
// --------------------------------------------------

ProcessPage::ProcessPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    setupConnections();

    updateProcesses();

    refreshTimer->start();
}

// --------------------------------------------------
// SETUP UI
// --------------------------------------------------

void ProcessPage::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    mainLayout->setContentsMargins(26, 22, 26, 22);
    mainLayout->setSpacing(17);

    // PAGE HEADING
    QHBoxLayout *headingLayout = new QHBoxLayout();

    QVBoxLayout *headingText = new QVBoxLayout();
    headingText->setSpacing(5);

    titleLabel = new QLabel("Running Processes");
    titleLabel->setObjectName("processTitle");

    QLabel *subtitle = new QLabel(
        "Monitor and manage running Linux processes"
    );
    subtitle->setObjectName("processSubtitle");

    headingText->addWidget(titleLabel);
    headingText->addWidget(subtitle);

    countLabel = new QLabel("0");
    countLabel->setObjectName("processCount");

    QVBoxLayout *countLayout = new QVBoxLayout();
    countLayout->setSpacing(3);

    QLabel *countHeading = new QLabel("TOTAL PROCESSES");
    countHeading->setObjectName("countHeading");

    countLayout->addWidget(countHeading);
    countLayout->addWidget(countLabel);

    QFrame *countCard = new QFrame();
    countCard->setObjectName("countCard");
    countCard->setLayout(countLayout);

    headingLayout->addLayout(headingText);
    headingLayout->addStretch();
    headingLayout->addWidget(countCard);

    mainLayout->addLayout(headingLayout);

    // SEARCH TOOLBAR
    QFrame *toolbarFrame = new QFrame();
    toolbarFrame->setObjectName("toolbarFrame");

    QHBoxLayout *toolbar = new QHBoxLayout(toolbarFrame);
    toolbar->setContentsMargins(13, 12, 13, 12);
    toolbar->setSpacing(10);

    searchInput = new QLineEdit();
    searchInput->setObjectName("processSearch");
    searchInput->setPlaceholderText(
        "Search by process name or PID..."
    );
    searchInput->setMinimumHeight(43);

    refreshButton = new QPushButton("Refresh");
    refreshButton->setObjectName("refreshButton");
    refreshButton->setMinimumHeight(43);
    refreshButton->setCursor(Qt::PointingHandCursor);

    terminateButton = new QPushButton("Terminate Selected");
    terminateButton->setObjectName("terminateButton");
    terminateButton->setMinimumHeight(43);
    terminateButton->setCursor(Qt::PointingHandCursor);
    terminateButton->setEnabled(false);

    toolbar->addWidget(searchInput, 1);
    toolbar->addWidget(refreshButton);
    toolbar->addWidget(terminateButton);

    mainLayout->addWidget(toolbarFrame);

    // PROCESS TABLE
    QFrame *tableContainer = new QFrame();
    tableContainer->setObjectName("tableContainer");

    QVBoxLayout *tableLayout = new QVBoxLayout(tableContainer);
    tableLayout->setContentsMargins(12, 12, 12, 12);
    tableLayout->setSpacing(10);

    QHBoxLayout *tableHeading = new QHBoxLayout();

    QLabel *tableTitle = new QLabel("Process List");
    tableTitle->setObjectName("tableTitle");

    visibleCountLabel = new QLabel("Showing 0 processes");
    visibleCountLabel->setObjectName("visibleCount");

    tableHeading->addWidget(tableTitle);
    tableHeading->addStretch();
    tableHeading->addWidget(visibleCountLabel);

    tableLayout->addLayout(tableHeading);

    processTable = new QTableWidget(this);
    processTable->setObjectName("processTable");

    processTable->setColumnCount(6);

    processTable->setHorizontalHeaderLabels({
        "PID",
        "PROCESS NAME",
        "OWNER",
        "STATE",
        "CPU USAGE (%)",
        "MEMORY (MB)"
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

    processTable->setFocusPolicy(Qt::StrongFocus);
    processTable->setAlternatingRowColors(true);

    processTable->verticalHeader()->setVisible(false);

    processTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    processTable->horizontalHeader()->setMinimumHeight(44);
    processTable->verticalHeader()->setDefaultSectionSize(39);

    processTable->setShowGrid(false);
    processTable->setMinimumHeight(400);

    processTable->setSortingEnabled(true);
    processTable->sortItems(4, Qt::DescendingOrder);

    tableLayout->addWidget(processTable, 1);
    mainLayout->addWidget(tableContainer, 1);

    // FOOTER
    QLabel *footer = new QLabel(
        "Process information is collected from Linux /proc. "
        "Termination is restricted by process ownership and permissions."
    );

    footer->setObjectName("processFooter");
    mainLayout->addWidget(footer);

    // STYLESHEET
    setStyleSheet(R"(
        QWidget {
            color: #e8edf5;
            font-family: "Ubuntu", "Arial";
        }

        QLabel#processTitle {
            color: #f4f6fb;
            font-size: 25px;
            font-weight: bold;
        }

        QLabel#processSubtitle {
            color: #8490a4;
            font-size: 12px;
        }

        QFrame#countCard {
            background-color: #111b29;
            border: 1px solid #24435b;
            border-radius: 10px;
            min-width: 135px;
            padding: 8px;
        }

        QLabel#countHeading {
            color: #8d9aae;
            font-size: 10px;
            font-weight: bold;
            letter-spacing: 1px;
        }

        QLabel#processCount {
            color: #22b8ff;
            font-size: 27px;
            font-weight: bold;
        }

        QFrame#toolbarFrame {
            background-color: #111722;
            border: 1px solid #283244;
            border-radius: 10px;
        }

        QLineEdit#processSearch {
            background-color: #0c111a;
            color: #e8edf5;
            border: 1px solid #303b4d;
            border-radius: 7px;
            padding: 10px 13px;
            font-size: 13px;
        }

        QLineEdit#processSearch:focus {
            border: 1px solid #22b8ff;
        }

        QPushButton#refreshButton {
            background-color: #192a3c;
            color: #dce9f7;
            border: 1px solid #31516e;
            border-radius: 7px;
            padding: 9px 17px;
            font-size: 12px;
            font-weight: bold;
        }

        QPushButton#refreshButton:hover {
            background-color: #24415d;
        }

        QPushButton#terminateButton {
            background-color: #612633;
            color: #ffffff;
            border: 1px solid #913b4d;
            border-radius: 7px;
            padding: 9px 17px;
            font-size: 12px;
            font-weight: bold;
        }

        QPushButton#terminateButton:hover {
            background-color: #803344;
        }

        QPushButton#terminateButton:disabled {
            background-color: #292d36;
            color: #777f8d;
            border: 1px solid #3a414d;
        }

        QFrame#tableContainer {
            background-color: #111722;
            border: 1px solid #283244;
            border-radius: 11px;
        }

        QLabel#tableTitle {
            color: #e9edf5;
            font-size: 14px;
            font-weight: bold;
        }

        QLabel#visibleCount {
            color: #8490a4;
            font-size: 11px;
        }

        QTableWidget#processTable {
            background-color: #0d131d;
            alternate-background-color: #131c29;
            color: #dce4f0;
            border: 1px solid #283244;
            border-radius: 7px;
            selection-background-color: #243b59;
            selection-color: #ffffff;
            font-size: 12px;
            outline: none;
        }

        QHeaderView::section {
            background-color: #192332;
            color: #aab7c9;
            padding: 11px;
            border: none;
            border-bottom: 1px solid #303b4d;
            font-size: 10px;
            font-weight: bold;
        }

        QTableWidget::item {
            padding-left: 8px;
            border: none;
        }

        QTableWidget::item:selected {
            background-color: #263d5b;
            color: #ffffff;
        }

        QLabel#processFooter {
            color: #77859a;
            font-size: 11px;
        }

        QScrollBar:vertical {
            background-color: #101722;
            width: 8px;
            border: none;
        }

        QScrollBar::handle:vertical {
            background-color: #424d60;
            border-radius: 4px;
            min-height: 25px;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0;
        }

        QScrollBar:horizontal {
            background-color: #101722;
            height: 8px;
            border: none;
        }

        QScrollBar::handle:horizontal {
            background-color: #424d60;
            border-radius: 4px;
            min-width: 25px;
        }

        QScrollBar::add-line:horizontal,
        QScrollBar::sub-line:horizontal {
            width: 0;
        }
    )");

    refreshTimer = new QTimer(this);
    refreshTimer->setInterval(1500);
}

// --------------------------------------------------
// CONNECTIONS
// --------------------------------------------------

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

    connect(
        processTable->selectionModel(),
        &QItemSelectionModel::selectionChanged,
        this,
        [this]()
        {
            updateTerminationButtonState();
        }
    );
}

// --------------------------------------------------
// UPDATE TERMINATION BUTTON STATE
// --------------------------------------------------

void ProcessPage::updateTerminationButtonState()
{
    const auto selectedRows =
        processTable->selectionModel()->selectedRows();

    if (selectedRows.isEmpty())
    {
        terminateButton->setEnabled(false);
        terminateButton->setToolTip("Select a process first.");
        return;
    }

    const int row = selectedRows.first().row();

    QTableWidgetItem *pidItem = processTable->item(row, 0);
    QTableWidgetItem *ownerItem = processTable->item(row, 2);

    if (!pidItem || !ownerItem)
    {
        terminateButton->setEnabled(false);
        return;
    }

    bool validPid = false;
    const pid_t pid = static_cast<pid_t>(
        pidItem->text().toLong(&validPid)
    );

    bool validUid = false;
    const uid_t ownerUid = static_cast<uid_t>(
        ownerItem->data(Qt::UserRole).toUInt(&validUid)
    );

    if (!validPid || !validUid)
    {
        terminateButton->setEnabled(false);
        return;
    }

    const bool isOwnProcess = (pid == getpid());
    const bool isSystemProcess = (pid <= 1);
    const bool belongsToAnotherUser = (ownerUid != getuid());

    // Allow the current application row to open its
    // explanatory protected-process dialog.
    const bool canOpenDialog =
        isOwnProcess ||
        (!isSystemProcess && !belongsToAnotherUser);

    terminateButton->setEnabled(canOpenDialog);

    if (isOwnProcess)
    {
        terminateButton->setToolTip(
            "This application is protected from self-termination."
        );
    }
    else if (isSystemProcess)
    {
        terminateButton->setToolTip(
            "Essential system processes are protected."
        );
    }
    else if (belongsToAnotherUser)
    {
        terminateButton->setToolTip(
            "This process belongs to another user."
        );
    }
    else
    {
        terminateButton->setToolTip(
            "Terminate the selected process."
        );
    }
}

// --------------------------------------------------
// UPDATE PROCESS INFORMATION
// --------------------------------------------------

void ProcessPage::updateProcesses()
{
    long selectedPid = -1;

    const auto selectedRows =
        processTable->selectionModel()->selectedRows();

    if (!selectedRows.isEmpty())
    {
        const int selectedRow = selectedRows.first().row();

        QTableWidgetItem *selectedItem =
            processTable->item(selectedRow, 0);

        if (selectedItem)
            selectedPid = selectedItem->text().toLong();
    }

    processMonitor.update();

    const auto processes = processMonitor.getProcesses();

    const int sortColumn =
        processTable->horizontalHeader()->sortIndicatorSection();

    const Qt::SortOrder sortOrder =
        processTable->horizontalHeader()->sortIndicatorOrder();

    processTable->setSortingEnabled(false);
    processTable->setRowCount(0);

    for (const ProcessInfo &process : processes)
    {
        const int row = processTable->rowCount();

        processTable->insertRow(row);

        const QString pidText =
            QString::number(process.pid);

        const QString processName =
            QString::fromStdString(process.name);

        const QString ownerName =
            getUsername(process.ownerUid);

        const QString stateText =
            QString(QChar(process.state));

        const double memoryMB =
            static_cast<double>(process.memoryUsage) / 1024.0;

        auto *pidItem =
            new NumericTableWidgetItem(pidText);

        auto *nameItem =
            new QTableWidgetItem(processName);

        auto *ownerItem =
            new QTableWidgetItem(ownerName);

        auto *stateItem =
            new QTableWidgetItem(stateText);

        auto *cpuItem =
            new NumericTableWidgetItem(
                QString::number(process.cpuUsage, 'f', 1)
            );

        auto *memoryItem =
            new NumericTableWidgetItem(
                QString::number(memoryMB, 'f', 2)
            );

        pidItem->setData(
            Qt::UserRole,
            QVariant::fromValue(static_cast<qlonglong>(process.pid))
        );

        ownerItem->setData(
            Qt::UserRole,
            QVariant::fromValue(static_cast<uint>(process.ownerUid))
        );

        cpuItem->setData(Qt::UserRole, process.cpuUsage);
        memoryItem->setData(Qt::UserRole, memoryMB);

        if (process.ownerUid != getuid())
        {
            ownerItem->setForeground(QBrush(QColor("#e0a45d")));
            ownerItem->setToolTip(
                "This process belongs to another user."
            );
        }
        else
        {
            ownerItem->setForeground(QBrush(QColor("#55c9a5")));
            ownerItem->setToolTip(
                "This process belongs to your user."
            );
        }

        processTable->setItem(row, 0, pidItem);
        processTable->setItem(row, 1, nameItem);
        processTable->setItem(row, 2, ownerItem);
        processTable->setItem(row, 3, stateItem);
        processTable->setItem(row, 4, cpuItem);
        processTable->setItem(row, 5, memoryItem);
    }

    processTable->setSortingEnabled(true);

    if (sortColumn >= 0 &&
        sortColumn < processTable->columnCount())
    {
        processTable->sortItems(sortColumn, sortOrder);
    }

    // Restore selection after refreshing.
    if (selectedPid > 0)
    {
        for (int row = 0;
             row < processTable->rowCount();
             ++row)
        {
            QTableWidgetItem *item =
                processTable->item(row, 0);

            if (item &&
                item->text() == QString::number(selectedPid))
            {
                processTable->selectRow(row);
                break;
            }
        }
    }

    countLabel->setText(
        QString::number(processes.size())
    );

    filterProcesses();
    updateTerminationButtonState();
}

// --------------------------------------------------
// SEARCH BY PID OR PROCESS NAME
// --------------------------------------------------

void ProcessPage::filterProcesses()
{
    const QString searchText =
        searchInput->text().trimmed();

    int visibleCount = 0;

    for (int row = 0;
         row < processTable->rowCount();
         ++row)
    {
        QTableWidgetItem *pidItem =
            processTable->item(row, 0);

        QTableWidgetItem *nameItem =
            processTable->item(row, 1);

        if (!pidItem || !nameItem)
            continue;

        const bool matches =
            pidItem->text().contains(
                searchText,
                Qt::CaseInsensitive
            ) ||
            nameItem->text().contains(
                searchText,
                Qt::CaseInsensitive
            );

        processTable->setRowHidden(row, !matches);

        if (matches)
            ++visibleCount;
    }

    visibleCountLabel->setText(
        QString("Showing %1 processes").arg(visibleCount)
    );

    updateTerminationButtonState();
}

// --------------------------------------------------
// TERMINATE SELECTED PROCESS
// --------------------------------------------------

void ProcessPage::terminateSelectedProcess()
{
    const auto selectedRows =
        processTable->selectionModel()->selectedRows();

    if (selectedRows.isEmpty())
    {
        QMessageBox::warning(
            this,
            "No Process Selected",
            "Please select a process row first."
        );
        return;
    }

    const int row = selectedRows.first().row();

    QTableWidgetItem *pidItem = processTable->item(row, 0);
    QTableWidgetItem *nameItem = processTable->item(row, 1);
    QTableWidgetItem *ownerItem = processTable->item(row, 2);

    if (!pidItem || !nameItem || !ownerItem)
        return;

    bool validPid = false;
    const long selectedPid =
        pidItem->text().toLong(&validPid);

    bool validUid = false;
    const uid_t ownerUid = static_cast<uid_t>(
        ownerItem->data(Qt::UserRole).toUInt(&validUid)
    );

    if (!validPid || !validUid || selectedPid <= 0)
    {
        QMessageBox::warning(
            this,
            "Invalid Process",
            "Unable to identify the selected process."
        );
        return;
    }

    const pid_t pid = static_cast<pid_t>(selectedPid);
    const QString processName = nameItem->text();
    const QString ownerName = ownerItem->text();

    const bool isOwnApplication = (pid == getpid());
    const bool isSystemProcess = (pid <= 1);
    const bool belongsToAnotherUser = (ownerUid != getuid());

    // Explain why this process cannot be terminated.
    if (isOwnApplication || isSystemProcess || belongsToAnotherUser)
    {
        QString explanation;

        if (isOwnApplication)
        {
            explanation =
                "This is the currently running Advanced System Monitor "
                "application. It is protected against self-termination "
                "through this interface.";
        }
        else if (isSystemProcess)
        {
            explanation =
                "This is an essential system process and is protected "
                "from termination through this interface.";
        }
        else
        {
            explanation =
                "This process belongs to another user. "
                "Your current account does not have permission "
                "to terminate it.";
        }

        QMessageBox information(this);

        information.setWindowTitle("Process Protected");
        information.setIcon(QMessageBox::Warning);

        information.setText(
            "<b>This process cannot be terminated.</b>"
        );

        information.setInformativeText(
            QString(
                "<b>Process:</b> %1<br>"
                "<b>PID:</b> %2<br>"
                "<b>Owner:</b> %3<br><br>"
                "%4"
            )
            .arg(processName.toHtmlEscaped())
            .arg(selectedPid)
            .arg(ownerName.toHtmlEscaped())
            .arg(explanation.toHtmlEscaped())
        );

        information.setStandardButtons(QMessageBox::Ok);

        information.setStyleSheet(R"(
            QMessageBox {
                background-color: #111722;
            }

            QMessageBox QLabel {
                color: #e8edf5;
                font-size: 13px;
                min-width: 350px;
            }

            QMessageBox QPushButton {
                background-color: #263d59;
                color: white;
                border: 1px solid #405c7d;
                border-radius: 6px;
                padding: 8px 20px;
                min-width: 75px;
                font-weight: bold;
            }

            QMessageBox QPushButton:hover {
                background-color: #345477;
            }
        )");

        information.exec();
        return;
    }

    // Confirmation dialog for an eligible process.
    QMessageBox confirmation(this);

    confirmation.setWindowTitle("Confirm Process Termination");
    confirmation.setIcon(QMessageBox::Warning);

    confirmation.setText(
        "<b>Are you sure you want to terminate this process?</b>"
    );

    confirmation.setInformativeText(
        QString(
            "<div style='margin-top:8px;'>"
            "<b>Selected Process:</b> %1<br>"
            "<b>Process ID:</b> %2<br>"
            "<b>Owner:</b> %3"
            "</div>"
            "<div style='margin-top:14px; color:#d99b42;'>"
            "<b>Important Note:</b><br>"
            "Terminating a process may close its associated "
            "application or interrupt its current work."
            "</div>"
        )
        .arg(processName.toHtmlEscaped())
        .arg(selectedPid)
        .arg(ownerName.toHtmlEscaped())
    );

    QPushButton *terminateAction =
        confirmation.addButton(
            "Terminate",
            QMessageBox::DestructiveRole
        );

    confirmation.addButton(
        "Cancel",
        QMessageBox::RejectRole
    );

    confirmation.setStyleSheet(R"(
        QMessageBox {
            background-color: #111722;
        }

        QMessageBox QLabel {
            color: #e8edf5;
            font-size: 13px;
            min-width: 350px;
        }

        QMessageBox QPushButton {
            background-color: #263d59;
            color: white;
            border: 1px solid #405c7d;
            border-radius: 6px;
            padding: 8px 20px;
            min-width: 85px;
            font-weight: bold;
        }

        QMessageBox QPushButton:hover {
            background-color: #345477;
        }
    )");

    confirmation.exec();

    if (confirmation.clickedButton() != terminateAction)
        return;

    refreshTimer->stop();

    if (processManager.terminateProcess(pid))
    {
        QMessageBox::information(
            this,
            "Termination Requested",
            "Termination signal sent successfully.\n"
            "The process may take a moment to exit."
        );

        updateProcesses();
    }
    else
    {
        const QString errorMessage =
            QString::fromStdString(
                processManager.getLastError()
            );

        QMessageBox msgBox(this);

        msgBox.setWindowTitle("Termination Failed");
        msgBox.setIcon(QMessageBox::Warning);

        msgBox.setText(
            "Unable to terminate the selected process."
        );

        msgBox.setInformativeText(
            "Reason: " +
            (errorMessage.trimmed().isEmpty()
                ? QString("Unknown error occurred.")
                : errorMessage)
        );

        msgBox.setStandardButtons(QMessageBox::Ok);

        msgBox.setStyleSheet(R"(
            QMessageBox {
                background-color: #111722;
            }

            QMessageBox QLabel {
                color: #e8edf5;
                font-size: 13px;
                min-width: 320px;
            }

            QMessageBox QPushButton {
                background-color: #263d59;
                color: white;
                border: 1px solid #405c7d;
                border-radius: 5px;
                padding: 7px 18px;
                min-width: 65px;
            }
        )");

        msgBox.exec();
    }

    refreshTimer->start();
}
