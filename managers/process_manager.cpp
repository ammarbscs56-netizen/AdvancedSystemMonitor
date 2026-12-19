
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
    // Protect essential and current application processes
    return pid <= 1 || pid == getpid();
}

bool ProcessManager::terminateProcess(pid_t pid)
{
    lastError.clear();

    // Check invalid PID
    if (pid <= 0)
    {
        lastError = "Invalid process ID.";
        return false;
    }

    // Check protected processes
    if (isProtectedProcess(pid))
    {
        lastError = "This is a protected system or application process.";
        return false;
    }

    // Check whether process exists
    std::string processPath =
        "/proc/" + std::to_string(pid);

    struct stat processInfo{};

    if (stat(processPath.c_str(), &processInfo) != 0)
    {
        if (errno == ENOENT || errno == ESRCH)
        {
            lastError = "Process no longer exists or has already stopped.";
        }
        else if (errno == EACCES || errno == EPERM)
        {
            lastError = "Permission denied while accessing process information.";
        }
        else
        {
            lastError = std::string("Unable to access process: ")
                      + std::strerror(errno);
        }

        return false;
    }

    // Check process ownership
    if (processInfo.st_uid != getuid())
    {
        lastError = "Permission denied: this process belongs to another user.";
        return false;
    }

    // Send SIGTERM signal
    if (kill(pid, SIGTERM) != 0)
    {
        if (errno == ESRCH)
        {
            lastError = "Process has already stopped.";
        }
        else if (errno == EPERM)
        {
            lastError = "Permission denied: insufficient privileges.";
        }
        else if (errno == EINVAL)
        {
            lastError = "Invalid termination signal.";
        }
        else
        {
            lastError = std::string("Termination failed: ")
                      + std::strerror(errno);
        }

        return false;
    }

    return true;
}

std::string ProcessManager::getLastError() const
{
    return lastError;
}
