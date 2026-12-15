
#include "disk_monitor.h"

#include <sys/statvfs.h>

DiskMonitor::DiskMonitor(const std::string &path)
    : mountPath(path),
      totalSpace(0),
      usedSpace(0),
      availableSpace(0)
{
    update();
}

bool DiskMonitor::readDiskInfo()
{
    struct statvfs diskInfo;

    if (statvfs(mountPath.c_str(), &diskInfo) != 0)
    {
        return false;
    }

    std::uint64_t blockSize = diskInfo.f_frsize;

    std::uint64_t newTotal =
        static_cast<std::uint64_t>(diskInfo.f_blocks) * blockSize;

    std::uint64_t newFree =
        static_cast<std::uint64_t>(diskInfo.f_bfree) * blockSize;

    std::uint64_t newAvailable =
        static_cast<std::uint64_t>(diskInfo.f_bavail) * blockSize;

    if (newTotal == 0 || newFree > newTotal ||
        newAvailable > newTotal)
    {
        return false;
    }

    totalSpace = newTotal;
    usedSpace = newTotal - newFree;
    availableSpace = newAvailable;

    return true;
}

void DiskMonitor::update()
{
    readDiskInfo();
}

std::uint64_t DiskMonitor::getTotalSpace() const
{
    return totalSpace;
}

std::uint64_t DiskMonitor::getUsedSpace() const
{
    return usedSpace;
}

std::uint64_t DiskMonitor::getAvailableSpace() const
{
    return availableSpace;
}

double DiskMonitor::getUsagePercentage() const
{
    if (totalSpace == 0)
    {
        return 0.0;
    }

    return (static_cast<double>(usedSpace) / totalSpace) * 100.0;
}
