
#ifndef MEMORY_MONITOR_H
#define MEMORY_MONITOR_H

#include <cstdint>

class MemoryMonitor
{
public:
    MemoryMonitor();

    void update();

    std::uint64_t getTotalMemory() const;
    std::uint64_t getUsedMemory() const;
    std::uint64_t getAvailableMemory() const;

    double getUsagePercentage() const;

private:
    std::uint64_t totalMemory;
    std::uint64_t usedMemory;
    std::uint64_t availableMemory;

    bool readMemoryInfo();
};

#endif
