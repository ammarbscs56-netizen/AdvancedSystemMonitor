
#ifndef PROCESS_MONITOR_H
#define PROCESS_MONITOR_H

#include <string>
#include <vector>
#include <cstdint>
#include <unordered_map>
#include <sys/types.h>

struct ProcessInfo
{
    pid_t pid = 0;
    std::string name;
    char state = '?';
    double cpuUsage = 0.0;
    std::uint64_t memoryUsage = 0; // Resident memory in KB
    uid_t ownerUid = 0;
};

class ProcessMonitor
{
public:
    ProcessMonitor();

    void update();

    std::vector<ProcessInfo> getProcesses() const;

private:
    std::vector<ProcessInfo> processes;

    std::unordered_map<pid_t, std::uint64_t> previousProcessTimes;

    std::uint64_t previousTotalCpuTime = 0;

    std::uint64_t readTotalCpuTime();

    bool readProcessInfo(
        pid_t pid,
        ProcessInfo &process,
        std::uint64_t &processCpuTime
    );

    void collectProcesses();
};

#endif
