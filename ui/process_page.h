
#ifndef PROCESS_PAGE_H
#define PROCESS_PAGE_H

#include <QWidget>

#include "../monitors/process_monitor.h"
#include "../managers/process_manager.h"

class QLabel;
class QLineEdit;
class QPushButton;
class QTableWidget;
class QTimer;

class ProcessPage : public QWidget
{
public:
    explicit ProcessPage(QWidget *parent = nullptr);

private:
    ProcessMonitor processMonitor;
    ProcessManager processManager;

    QLabel *titleLabel = nullptr;
    QLabel *countLabel = nullptr;
    QLabel *visibleCountLabel = nullptr;

    QLineEdit *searchInput = nullptr;

    QPushButton *refreshButton = nullptr;
    QPushButton *terminateButton = nullptr;

    QTableWidget *processTable = nullptr;
    QTimer *refreshTimer = nullptr;

    void setupUi();
    void setupConnections();

    void updateProcesses();
    void filterProcesses();
    void terminateSelectedProcess();
    void updateTerminationButtonState();
};

#endif
