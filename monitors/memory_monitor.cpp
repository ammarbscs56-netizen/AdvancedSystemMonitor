
#include "memory_monitor.h"

#include <fstream>
#include <sstream>
#include <string>

MemoryMonitor::MemoryMonitor()
    : totalMemory(0),
      usedMemory(0),
      availableMemory(0)
{
    update();
}

bool MemoryMonitor::readMemoryInfo()
{
    std::ifstream file("/proc/meminfo");

    if (!file.is_open())
    {
        return false;
    }

    std::string line;

    std::uint64_t newTotal = 0;
    std::uint64_t newAvailable = 0;

    while (std::getline(file, line))
    {
        std::istringstream stream(line);

        std::string label;
        std::uint64_t value = 0;

        stream >> label >> value;

        if (label == "MemTotal:")
        {
            newTotal = value;
        }
        else if (label == "MemAvailable:")
        {
            newAvailable = value;
        }
    }

    if (newTotal == 0 || newAvailable > newTotal)
    {
        return false;
    }

    totalMemory = newTotal;
    availableMemory = newAvailable;
    usedMemory = totalMemory - availableMemory;

    return true;
}

void MemoryMonitor::update()
{
    readMemoryInfo();
}

std::uint64_t MemoryMonitor::getTotalMemory() const
{
    return totalMemory;
}

std::uint64_t MemoryMonitor::getUsedMemory() const
{
    return usedMemory;
}

std::uint64_t MemoryMonitor::getAvailableMemory() const
{
    return availableMemory;
}

double MemoryMonitor::getUsagePercentage() const
{
    if (totalMemory == 0)
    {
        return 0.0;
    }

    return (static_cast<double>(usedMemory) / totalMemory) * 100.0;
}
