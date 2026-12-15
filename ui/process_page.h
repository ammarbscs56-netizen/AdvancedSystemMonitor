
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

    QLabel *titleLabel;
    QLabel *countLabel;

    QLineEdit *searchInput;

    QPushButton *refreshButton;
    QPushButton *terminateButton;

    QTableWidget *processTable;
    QTimer *refreshTimer;

    void setupUi();
    void setupConnections();

    void updateProcesses();
    void filterProcesses();
    void terminateSelectedProcess();
};

#endif
