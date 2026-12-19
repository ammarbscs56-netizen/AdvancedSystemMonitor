
#ifndef STORAGE_PAGE_H
#define STORAGE_PAGE_H

#include <QWidget>
#include <QString>
#include <cstdint>

class QLabel;
class QProgressBar;
class QTimer;
class DiskMonitor;

class StoragePage : public QWidget
{
public:
    explicit StoragePage(QWidget *parent = nullptr);
    ~StoragePage() override;

private:
    DiskMonitor *diskMonitor = nullptr;
    QTimer *refreshTimer = nullptr;

    QLabel *totalValue = nullptr;
    QLabel *usedValue = nullptr;
    QLabel *availableValue = nullptr;
    QLabel *usageValue = nullptr;

    QLabel *donutCenterValue = nullptr;
    QLabel *donutCenterCaption = nullptr;

    QLabel *usedBarValue = nullptr;
    QLabel *availableBarValue = nullptr;

    QLabel *mountValue = nullptr;
    QLabel *filesystemValue = nullptr;
    QLabel *statusValue = nullptr;

    QProgressBar *usedBar = nullptr;
    QProgressBar *availableBar = nullptr;

    QWidget *donutWidget = nullptr;

    void setupUi();
    void setupConnections();
    void refreshStorage();

    QString formatBytes(std::uint64_t bytes) const;
    void updateDonut(double percentage);
};

#endif
    