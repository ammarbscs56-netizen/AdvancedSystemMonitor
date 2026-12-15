
#include "../monitors/memory_monitor.h"

#include <iostream>
#include <iomanip>

int main()
{
    MemoryMonitor memory;

    memory.update();

    double total = memory.getTotalMemory() / 1024.0;
    double used = memory.getUsedMemory() / 1024.0;
    double available = memory.getAvailableMemory() / 1024.0;

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Memory Monitoring Results\n";
    std::cout << "-------------------------\n";

    std::cout << "Total RAM: "
              << total << " MB\n";

    std::cout << "Used RAM: "
              << used << " MB\n";

    std::cout << "Available RAM: "
              << available << " MB\n";

    std::cout << "Memory Usage: "
              << memory.getUsagePercentage() << "%\n";

    return 0;
}
