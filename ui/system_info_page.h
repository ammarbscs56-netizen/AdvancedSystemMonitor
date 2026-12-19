#ifndef SYSTEM_INFO_PAGE_H
#define SYSTEM_INFO_PAGE_H

#include <QWidget>
#include <QString>

class QLabel;
class QTimer;

class SystemInfoPage : public QWidget
{
public:
    explicit SystemInfoPage(QWidget *parent = nullptr);

private:
    // Overview information
    QLabel *osValue = nullptr;
    QLabel *processorValue = nullptr;
    QLabel *coresValue = nullptr;
    QLabel *memoryValue = nullptr;

    // System details
    QLabel *kernelValue = nullptr;
    QLabel *hostnameValue = nullptr;
    QLabel *architectureValue = nullptr;
    QLabel *uptimeValue = nullptr;

    // Page status
    QLabel *statusLabel = nullptr;
    QLabel *updatedLabel = nullptr;

    // Automatic refresh
    QTimer *refreshTimer = nullptr;

    void setupUi();
    void refreshSystemInfo();

    QString readOsName() const;
    QString readCpuModel() const;
    QString readUptime() const;
};

#endif