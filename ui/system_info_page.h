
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
    QLabel *osValue;
    QLabel *kernelValue;
    QLabel *hostnameValue;
    QLabel *architectureValue;
    QLabel *processorValue;
    QLabel *coresValue;
    QLabel *memoryValue;
    QLabel *uptimeValue;

    QTimer *refreshTimer;

    void setupUi();
    void refreshSystemInfo();

    QString readOsName() const;
    QString readCpuModel() const;
    QString readUptime() const;
};

#endif
