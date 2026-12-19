
#include "process_monitor.h"

#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <unistd.h>
#include <thread>
#include <unordered_map>
#include <system_error>
#include <utility>
#include <charconv>
#include <sys/stat.h>

ProcessMonitor::ProcessMonitor()
{
    update();
}

std::uint64_t ProcessMonitor::readTotalCpuTime()
{
    std::ifstream file("/proc/stat");

    if (!file.is_open())
        return 0;

    std::string label;
    std::uint64_t value = 0;
    std::uint64_t total = 0;

    file >> label;

    if (label != "cpu")
        return 0;

    while (file >> value)
        total += value;

    return total;
}

bool ProcessMonitor::readProcessInfo(
    pid_t pid,
    ProcessInfo &process,
    std::uint64_t &processCpuTime)
{
    const std::string processPath =
        "/proc/" + std::to_string(pid);

    // Read process owner UID.
    struct stat processStat{};

    if (stat(processPath.c_str(), &processStat) != 0)
        return false;

    process.ownerUid = processStat.st_uid;

    // Read process stat information.
    std::ifstream statFile(processPath + "/stat");

    if (!statFile.is_open())
        return false;

    std::string statLine;

    if (!std::getline(statFile, statLine))
        return false;

    const std::size_t openBracket = statLine.find('(');
    const std::size_t closeBracket = statLine.rfind(')');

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

    if (!(stream >> process.state >> parentPid))
        return false;

    // Skip fields 5 through 13.
    std::string ignored;

    for (int i = 0; i < 9; ++i)
    {
        if (!(stream >> ignored))
            return false;
    }

    // Read fields 14 and 15.
    std::uint64_t userTime = 0;
    std::uint64_t systemTime = 0;

    if (!(stream >> userTime >> systemTime))
        return false;

    processCpuTime = userTime + systemTime;

    // Read resident memory from /proc/PID/status.
    std::ifstream statusFile(processPath + "/status");

    if (!statusFile.is_open())
        return false;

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

    const std::uint64_t currentTotalCpuTime =
        readTotalCpuTime();

    if (currentTotalCpuTime == 0)
        return;

    unsigned int coreCount =
        std::thread::hardware_concurrency();

    if (coreCount == 0)
        coreCount = 1;

    std::unordered_map<pid_t, std::uint64_t>
        currentProcessTimes;

    std::error_code ec;

    std::filesystem::directory_iterator iterator(
        "/proc",
        std::filesystem::directory_options::skip_permission_denied,
        ec
    );

    const std::filesystem::directory_iterator end;

    while (!ec && iterator != end)
    {
        const std::filesystem::directory_entry entry = *iterator;

        std::error_code entryError;

        const bool isDirectory =
            entry.is_directory(entryError);

        if (!entryError && isDirectory)
        {
            const std::string directoryName =
                entry.path().filename().string();

            // Only numeric directory names represent PIDs.
            if (!directoryName.empty() &&
                directoryName.find_first_not_of("0123456789")
                    == std::string::npos)
            {
                pid_t pid = 0;

                const auto result = std::from_chars(
                    directoryName.data(),
                    directoryName.data() + directoryName.size(),
                    pid
                );

                if (result.ec == std::errc() &&
                    result.ptr == directoryName.data() + directoryName.size() &&
                    pid > 0)
                {
                    ProcessInfo process{};

                    std::uint64_t currentProcessCpuTime = 0;

                    if (readProcessInfo(
                            pid,
                            process,
                            currentProcessCpuTime))
                    {
                        const auto previous =
                            previousProcessTimes.find(pid);

                        if (previous != previousProcessTimes.end() &&
                            currentTotalCpuTime > previousTotalCpuTime &&
                            currentProcessCpuTime >= previous->second)
                        {
                            const std::uint64_t processDifference =
                                currentProcessCpuTime - previous->second;

                            const std::uint64_t systemDifference =
                                currentTotalCpuTime - previousTotalCpuTime;

                            process.cpuUsage =
                                100.0 * coreCount *
                                static_cast<double>(processDifference) /
                                static_cast<double>(systemDifference);
                        }

                        currentProcessTimes[pid] =
                            currentProcessCpuTime;

                        processes.push_back(std::move(process));
                    }
                }
            }
        }

        iterator.increment(ec);
    }

    previousProcessTimes = std::move(currentProcessTimes);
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
