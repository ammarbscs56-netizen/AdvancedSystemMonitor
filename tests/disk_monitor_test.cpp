
#include "../monitors/disk_monitor.h"

#include <iostream>
#include <iomanip>

int main()
{
    DiskMonitor disk("/");

    disk.update();

    // Convert bytes into GB
    double total =
        disk.getTotalSpace() / (1024.0 * 1024.0 * 1024.0);

    double used =
        disk.getUsedSpace() / (1024.0 * 1024.0 * 1024.0);

    double available =
        disk.getAvailableSpace() / (1024.0 * 1024.0 * 1024.0);

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Disk Monitoring Results\n";
    std::cout << "-----------------------\n";

    std::cout << "Total Disk Space: "
              << total << " GB\n";

    std::cout << "Used Disk Space: "
              << used << " GB\n";

    std::cout << "Available Disk Space: "
              << available << " GB\n";

    std::cout << "Disk Usage: "
              << disk.getUsagePercentage() << "%\n";

    return 0;
}
