
#include "disk_monitor.h"

#include <sys/statvfs.h>

DiskMonitor::DiskMonitor(const std::string &path)
    : mountPath(path),
      totalSpace(0),
      usedSpace(0),
      availableSpace(0),
      valid(false)
{
    update();
}

bool DiskMonitor::readDiskInfo()
{
    struct statvfs diskInfo {};

    if (statvfs(mountPath.c_str(), &diskInfo) != 0)
        return false;

    const std::uint64_t blockSize =
        static_cast<std::uint64_t>(diskInfo.f_frsize);

    if (blockSize == 0)
        return false;

    const std::uint64_t newTotal =
        static_cast<std::uint64_t>(diskInfo.f_blocks) * blockSize;

    const std::uint64_t newFree =
        static_cast<std::uint64_t>(diskInfo.f_bfree) * blockSize;

    const std::uint64_t newAvailable =
        static_cast<std::uint64_t>(diskInfo.f_bavail) * blockSize;

    if (newTotal == 0 ||
        newFree > newTotal ||
        newAvailable > newTotal)
    {
        return false;
    }

    // Calculate used space using total minus all free blocks.
    const std::uint64_t newUsed = newTotal - newFree;

    totalSpace = newTotal;
    usedSpace = newUsed;
    availableSpace = newAvailable;

    return true;
}

void DiskMonitor::update()
{
    valid = readDiskInfo();

    if (!valid)
    {
        totalSpace = 0;
        usedSpace = 0;
        availableSpace = 0;
    }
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
    if (!valid || totalSpace == 0)
        return 0.0;

    return (static_cast<double>(usedSpace) /
            static_cast<double>(totalSpace)) * 100.0;
}

bool DiskMonitor::isValid() const
{
    return valid;
}
    