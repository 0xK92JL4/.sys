/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Process.cpp                                            ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/22 13:51:25 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/22 13:51:28 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "core/Process.h"

#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>

namespace
{
    static const int NOT_STARTED = 127;
}

int Process::run(const std::vector<std::string> &command, bool quiet)
{
    std::vector<char *> arguments;
    pid_t pid;
    int status = 0;

    if (command.empty())
    {
        return NOT_STARTED;
    }
    for (const std::string &word : command)
    {
        arguments.push_back(const_cast<char *>(word.c_str()));
    }
    arguments.push_back(nullptr);

    pid = fork();
    if (pid < 0)
    {
        return NOT_STARTED;
    }
    if (pid == 0)
    {
        if (quiet)
        {
            int devNull = open("/dev/null", O_WRONLY);

            if (devNull >= 0)
            {
                dup2(devNull, STDOUT_FILENO);
                dup2(devNull, STDERR_FILENO);
            }
        }
        execvp(arguments[0], arguments.data());
        _exit(NOT_STARTED);
    }

    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : NOT_STARTED;
}
