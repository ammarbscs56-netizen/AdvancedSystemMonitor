
#include "cpu_monitor.h"

#include <fstream>
#include <sstream>
#include <string>

CpuMonitor::CpuMonitor()
    : overallUsage(0.0)
{
    previousReadings = readCpuTimes();
    coreUsages.resize(previousReadings.size() > 0
                          ? previousReadings.size() - 1
                          : 0,
                      0.0);
}

std::vector<CpuMonitor::CpuTimes> CpuMonitor::readCpuTimes()
{
    std::vector<CpuTimes> readings;

    std::ifstream file("/proc/stat");

    if (!file.is_open())
    {
        return readings;
    }

    std::string line;

    while (std::getline(file, line))
    {
        if (line.compare(0, 3, "cpu") != 0)
        {
            break;
        }

        std::istringstream stream(line);

        std::string cpuLabel;
        stream >> cpuLabel;

        CpuTimes times;

        std::uint64_t user = 0;
        std::uint64_t nice = 0;
        std::uint64_t system = 0;
        std::uint64_t idle = 0;
        std::uint64_t iowait = 0;
        std::uint64_t irq = 0;
        std::uint64_t softirq = 0;
        std::uint64_t steal = 0;
        std::uint64_t guest = 0;
        std::uint64_t guestNice = 0;

        stream >> user >> nice >> system >> idle
               >> iowait >> irq >> softirq >> steal
               >> guest >> guestNice;

        times.idle = idle + iowait;

        times.total = user + nice + system + idle
                    + iowait + irq + softirq + steal;

        readings.push_back(times);
    }

    return readings;
}

void CpuMonitor::update()
{
    std::vector<CpuTimes> currentReadings = readCpuTimes();

    if (currentReadings.empty())
    {
        return;
    }

    if (previousReadings.size() != currentReadings.size())
    {
        previousReadings = currentReadings;
        coreUsages.assign(currentReadings.size() - 1, 0.0);
        overallUsage = 0.0;
        return;
    }

    auto calculateUsage = [](const CpuTimes &previous,
                             const CpuTimes &current) -> double
    {
        if (current.total <= previous.total ||
            current.idle < previous.idle)
        {
            return 0.0;
        }

        std::uint64_t totalDifference =
            current.total - previous.total;

        std::uint64_t idleDifference =
            current.idle - previous.idle;

        if (totalDifference == 0)
        {
            return 0.0;
        }

        double usage =
            100.0 * (totalDifference - idleDifference)
            / totalDifference;

        return usage;
    };

    overallUsage = calculateUsage(
        previousReadings[0],
        currentReadings[0]
    );

    coreUsages.clear();

    for (std::size_t i = 1; i < currentReadings.size(); ++i)
    {
        coreUsages.push_back(
            calculateUsage(previousReadings[i], currentReadings[i])
        );
    }

    previousReadings = currentReadings;
}

double CpuMonitor::getOverallUsage() const
{
    return overallUsage;
}

std::vector<double> CpuMonitor::getCoreUsages() const
{
    return coreUsages;
}
