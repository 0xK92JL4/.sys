/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  CmusClient.cpp                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:58:25 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:58:35 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "services/CmusClient.h"
#include "core/MusicError.h"
#include "core/Process.h"

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <sstream>
#include <unistd.h>

namespace
{
    static const char *const QUERY_COMMAND = "cmus-remote -Q 2>/dev/null";
    static const std::string FILE_PREFIX = "file ";
}

std::string CmusClient::parseFile(const std::string &status)
{
    std::istringstream lines(status);
    std::string line;

    while (std::getline(lines, line))
    {
        if (line.compare(0, FILE_PREFIX.size(), FILE_PREFIX) == 0)
        {
            return line.substr(FILE_PREFIX.size());
        }
    }
    return "";
}

std::string CmusClient::currentFile()
{
    std::FILE *pipe = popen(QUERY_COMMAND, "r");
    std::string output;
    char buffer[4096];
    std::size_t count;

    if (pipe == nullptr)
    {
        throw MusicError("cannot run cmus-remote");
    }
    while ((count = std::fread(buffer, 1, sizeof(buffer), pipe)) > 0)
    {
        output.append(buffer, count);
    }
    if (pclose(pipe) != 0)
    {
        throw MusicError("cannot reach cmus (is it running? is cmus-remote installed?)");
    }

    std::string file = parseFile(output);
    if (file.empty())
    {
        throw MusicError("cmus is not playing anything");
    }
    return file;
}

void CmusClient::launch(const std::vector<std::string> &command)
{
    std::vector<char *> arguments;

    for (const std::string &word : command)
    {
        arguments.push_back(const_cast<char *>(word.c_str()));
    }
    arguments.push_back(nullptr);

    std::fflush(stdout);
    std::fflush(stderr);
    execvp(arguments[0], arguments.data());
    throw MusicError("cannot launch '" + command[0] + "': " + std::strerror(errno));
}

void CmusClient::play(const std::string &path)
{
    if (Process::run({"cmus-remote", "-f", path}, true) != 0)
    {
        throw MusicError("cannot reach cmus (is it running? is cmus-remote installed?)");
    }
}

bool CmusClient::isRunning()
{
    return Process::run({"cmus-remote", "-Q"}, true) == 0;
}
