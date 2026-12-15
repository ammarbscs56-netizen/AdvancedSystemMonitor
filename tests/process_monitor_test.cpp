
#include "../monitors/process_monitor.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <thread>
#include <chrono>

int main()
{
    ProcessMonitor monitor;

    for (int sample = 1; sample <= 5; ++sample)
    {
        monitor.update();

        auto processes = monitor.getProcesses();

        std::sort(
            processes.begin(),
            processes.end(),
            [](const ProcessInfo &a, const ProcessInfo &b)
            {
                return a.cpuUsage > b.cpuUsage;
            }
        );

        std::cout << "\nSample " << sample << '\n';
        std::cout << "Processes detected: "
                  << processes.size() << '\n';

        std::cout << std::fixed << std::setprecision(2);

        for (std::size_t i = 0;
             i < std::min(processes.size(),
                          static_cast<std::size_t>(5));
             ++i)
        {
            const auto &p = processes[i];

            std::cout << "PID: " << p.pid
                      << " | Name: " << p.name
                      << " | CPU: " << p.cpuUsage << "%"
                      << " | Memory: " << p.memoryUsage << " KB\n";
        }

        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }

    return 0;
}
