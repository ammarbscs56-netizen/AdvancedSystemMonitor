
#include "../monitors/cpu_monitor.h"

#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>

int main()
{
    CpuMonitor cpu;

    for (int sample = 1; sample <= 5; ++sample)
    {
        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );

        cpu.update();

        std::cout << "\nSample " << sample << '\n';

        std::cout << "Overall CPU Usage: "
                  << std::fixed << std::setprecision(2)
                  << cpu.getOverallUsage() << "%\n";

        auto cores = cpu.getCoreUsages();

        for (std::size_t i = 0; i < cores.size(); ++i)
        {
            std::cout << "Core " << i << ": "
                      << cores[i] << "%\n";
        }
    }

    return 0;
}
