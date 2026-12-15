
#ifndef PROCESS_MANAGER_H
#define PROCESS_MANAGER_H

#include <string>
#include <sys/types.h>

class ProcessManager
{
public:
    ProcessManager();

    bool terminateProcess(pid_t pid);

    std::string getLastError() const;

private:
    std::string lastError;

    bool isProtectedProcess(pid_t pid);
};

#endif
