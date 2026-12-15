
#include "../managers/process_manager.h"

#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    ProcessManager manager;

    // Create a harmless child process for testing.
    pid_t childPid = fork();

    if (childPid < 0)
    {
        std::cerr << "Failed to create test process.\n";
        return 1;
    }

    if (childPid == 0)
    {
        // Child process waits until it receives a signal.
        while (true)
            pause();
    }

    std::cout << "Test process PID: " << childPid << '\n';

    // Request graceful termination.
    if (manager.terminateProcess(childPid))
    {
        std::cout << "Termination request sent successfully.\n";
    }
    else
    {
        std::cout << "Termination request failed: "
                  << manager.getLastError() << '\n';

        return 1;
    }

    // Wait for the child process to finish.
    int status = 0;

    if (waitpid(childPid, &status, 0) == childPid)
    {
        std::cout << "Test process terminated successfully.\n";
    }
    else
    {
        std::cerr << "Failed to verify process termination.\n";
        return 1;
    }

    return 0;
}
