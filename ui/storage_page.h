
#ifndef STORAGE_PAGE_H
#define STORAGE_PAGE_H

#include <QWidget>
#include <cstdint>

class QLabel;
class QProgressBar;
class QTimer;

class DiskMonitor;

class StoragePage : public QWidget
{
public:
    explicit StoragePage(QWidget *parent = nullptr);

private:
    DiskMonitor *diskMonitor;
    QTimer *refreshTimer;

    QLabel *totalValue;
    QLabel *usedValue;
    QLabel *availableValue;
    QLabel *usageValue;
    QLabel *mountValue;
    QLabel *filesystemValue;

    QProgressBar *usageBar;

    void setupUi();
    void refreshStorage();
    QString formatBytes(std::uint64_t bytes) const;
};

#endif
