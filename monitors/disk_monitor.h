
#ifndef DISK_MONITOR_H
#define DISK_MONITOR_H

#include <cstdint>
#include <string>

class DiskMonitor
{
public:
    explicit DiskMonitor(const std::string &path = "/");

    void update();

    std::uint64_t getTotalSpace() const;
    std::uint64_t getUsedSpace() const;
    std::uint64_t getAvailableSpace() const;

    double getUsagePercentage() const;

    bool isValid() const;

private:
    std::string mountPath;

    std::uint64_t totalSpace;
    std::uint64_t usedSpace;
    std::uint64_t availableSpace;

    bool valid;

    bool readDiskInfo();
};

#endif
