
#include "process_manager.h"

#include <cerrno>
#include <csignal>
#include <cstring>
#include <unistd.h>
#include <sys/stat.h>

ProcessManager::ProcessManager()
{
    lastError.clear();
}

bool ProcessManager::isProtectedProcess(pid_t pid)
{
    // Never allow termination of essential or current processes.
    return pid <= 1 || pid == getpid();
}

bool ProcessManager::terminateProcess(pid_t pid)
{
    lastError.clear();

    // Validate PID.
    if (pid <= 0)
    {
        lastError = "Invalid process ID.";
        return false;
    }

    // Protect essential processes.
    if (isProtectedProcess(pid))
    {
        lastError = "This process is protected.";
        return false;
    }

    // Check process information and ownership.
    std::string processPath = "/proc/" + std::to_string(pid);

    struct stat processInfo{};

    if (stat(processPath.c_str(), &processInfo) != 0)
    {
        lastError = "Process does not exist or cannot be accessed.";
        return false;
    }

    // Only manage processes owned by the current user.
    if (processInfo.st_uid != getuid())
    {
        lastError = "Permission denied: process belongs to another user.";
        return false;
    }

    // Request graceful termination.
    if (kill(pid, SIGTERM) != 0)
    {
        lastError = std::strerror(errno);
        return false;
    }

    return true;
}

std::string ProcessManager::getLastError() const
{
    return lastError;
}
