
#include "process_monitor.h"

#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <unistd.h>
#include <thread>

ProcessMonitor::ProcessMonitor()
{
    update();
}

std::uint64_t ProcessMonitor::readTotalCpuTime()
{
    std::ifstream file("/proc/stat");

    if (!file.is_open())
    {
        return 0;
    }

    std::string label;
    std::uint64_t value = 0;
    std::uint64_t total = 0;

    file >> label;

    if (label != "cpu")
    {
        return 0;
    }

    while (file >> value)
    {
        total += value;
    }

    return total;
}

bool ProcessMonitor::readProcessInfo(
    pid_t pid,
    ProcessInfo &process,
    std::uint64_t &processCpuTime)
{
    std::string processPath =
        "/proc/" + std::to_string(pid);

    std::ifstream statFile(processPath + "/stat");

    if (!statFile.is_open())
    {
        return false;
    }

    std::string statLine;

    if (!std::getline(statFile, statLine))
    {
        return false;
    }

    std::size_t openBracket = statLine.find('(');
    std::size_t closeBracket = statLine.rfind(')');

    if (openBracket == std::string::npos ||
        closeBracket == std::string::npos ||
        closeBracket <= openBracket)
    {
        return false;
    }

    process.pid = pid;

    process.name = statLine.substr(
        openBracket + 1,
        closeBracket - openBracket - 1
    );

    std::istringstream stream(
        statLine.substr(closeBracket + 2)
    );

    long parentPid = 0;

    stream >> process.state >> parentPid;

    // Skip fields 5 through 13
    std::string ignored;

    for (int i = 0; i < 9; ++i)
    {
        if (!(stream >> ignored))
        {
            return false;
        }
    }

    // Fields 14 and 15: utime and stime
    std::uint64_t userTime = 0;
    std::uint64_t systemTime = 0;

    if (!(stream >> userTime >> systemTime))
    {
        return false;
    }

    processCpuTime = userTime + systemTime;

    // Read resident memory
    std::ifstream statusFile(processPath + "/status");

    if (!statusFile.is_open())
    {
        return false;
    }

    std::string line;
    std::uint64_t memory = 0;

    while (std::getline(statusFile, line))
    {
        if (line.rfind("VmRSS:", 0) == 0)
        {
            std::istringstream memoryStream(line);

            std::string label;
            memoryStream >> label >> memory;

            break;
        }
    }

    process.memoryUsage = memory;
    process.cpuUsage = 0.0;

    return true;
}

void ProcessMonitor::collectProcesses()
{
    processes.clear();

    std::uint64_t currentTotalCpuTime =
        readTotalCpuTime();

    if (currentTotalCpuTime == 0)
    {
        return;
    }

    unsigned int coreCount =
        std::thread::hardware_concurrency();

    if (coreCount == 0)
    {
        coreCount = 1;
    }

    std::unordered_map<pid_t, std::uint64_t>
        currentProcessTimes;

    for (const auto &entry :
         std::filesystem::directory_iterator(
             "/proc",
             std::filesystem::directory_options::skip_permission_denied))
    {
        if (!entry.is_directory())
        {
            continue;
        }

        std::string directoryName =
            entry.path().filename().string();

        if (directoryName.empty() ||
            directoryName.find_first_not_of("0123456789")
                != std::string::npos)
        {
            continue;
        }

        pid_t pid = static_cast<pid_t>(
            std::stol(directoryName)
        );

        ProcessInfo process{};

        std::uint64_t currentProcessCpuTime = 0;

        if (!readProcessInfo(
                pid,
                process,
                currentProcessCpuTime))
        {
            continue;
        }

        auto previous =
            previousProcessTimes.find(pid);

        if (previous != previousProcessTimes.end() &&
            currentTotalCpuTime > previousTotalCpuTime &&
            currentProcessCpuTime >= previous->second)
        {
            std::uint64_t processDifference =
                currentProcessCpuTime - previous->second;

            std::uint64_t systemDifference =
                currentTotalCpuTime - previousTotalCpuTime;

            process.cpuUsage =
                100.0 * coreCount * processDifference
                / systemDifference;
        }

        currentProcessTimes[pid] =
            currentProcessCpuTime;

        processes.push_back(process);
    }

    previousProcessTimes =
        std::move(currentProcessTimes);

    previousTotalCpuTime = currentTotalCpuTime;
}

void ProcessMonitor::update()
{
    collectProcesses();
}

std::vector<ProcessInfo> ProcessMonitor::getProcesses() const
{
    return processes;
}
