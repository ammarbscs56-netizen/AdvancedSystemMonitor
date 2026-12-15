
#ifndef CPU_MONITOR_H
#define CPU_MONITOR_H

#include <cstdint>
#include <vector>

class CpuMonitor
{
public:
    CpuMonitor();

    void update();

    double getOverallUsage() const;
    std::vector<double> getCoreUsages() const;

private:
    struct CpuTimes
    {
        std::uint64_t total = 0;
        std::uint64_t idle = 0;
    };

    std::vector<CpuTimes> readCpuTimes();

    std::vector<CpuTimes> previousReadings;

    double overallUsage;
    std::vector<double> coreUsages;
};

#endif
