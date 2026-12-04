#include "TestSupport.h"

#include <algorithm>
#include <cerrno>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <poll.h>
#include <stdexcept>
#include <system_error>
#include <sstream>
#include <signal.h>
#include <fcntl.h>
#include <cstdint>
#include <iterator>

#include <sqlite3.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

ProcessResult runCli(
    const std::vector<std::string> &args,
    std::chrono::milliseconds timeout)
{
    int pipes[2];

    if (pipe(pipes) == -1)
        throw std::runtime_error("pipe failed");

    const pid_t pid = fork();

    if (pid == -1)
    {
        close(pipes[0]);
        close(pipes[1]);
        throw std::runtime_error("fork failed");
    }

    if (pid == 0)
    {
        setpgid(0, 0);
        close(pipes[0]);
        dup2(pipes[1], STDOUT_FILENO);
        dup2(pipes[1], STDERR_FILENO);
        close(pipes[1]);

        const std::string executable = MUSIC_CLI_TEST_BIN;

        std::vector<char *> argv;
        argv.push_back(const_cast<char *>(executable.c_str()));

        for (const std::string &arg : args)
            argv.push_back(const_cast<char *>(arg.c_str()));

        argv.push_back(nullptr);

        execv(executable.c_str(), argv.data());
        _exit(127);
    }

    close(pipes[1]);
    setpgid(pid, pid);

    const int flags = fcntl(pipes[0], F_GETFL, 0);

    if (flags == -1 || fcntl(pipes[0], F_SETFL, flags | O_NONBLOCK) == -1)
    {
        close(pipes[0]);
        kill(-pid, SIGKILL);
        kill(pid, SIGKILL);
        waitpid(pid, nullptr, 0);
        throw std::runtime_error("fcntl failed");
    }

    ProcessResult result{0, {}, false};
    const auto deadline = std::chrono::steady_clock::now() + timeout;
    bool pipeClosed = false;
    bool childExited = false;
    int status = 0;

    while (!pipeClosed || !childExited)
    {
        char buffer[4096];

        while (!pipeClosed)
        {
            const ssize_t bytesRead = read(pipes[0], buffer, sizeof(buffer));

            if (bytesRead > 0)
                result.output.append(buffer, static_cast<std::size_t>(bytesRead));
            else if (bytesRead == 0)
                pipeClosed = true;
            else if (errno == EINTR)
                continue;
            else if (errno == EAGAIN || errno == EWOULDBLOCK)
                break;
            else
                pipeClosed = true;
        }

        if (!childExited)
        {
            const pid_t waited = waitpid(pid, &status, WNOHANG);

            if (waited == pid)
                childExited = true;
            else if (waited == -1 && errno != EINTR)
            {
                close(pipes[0]);
                kill(-pid, SIGKILL);
                throw std::runtime_error("waitpid failed");
            }
        }

        if (pipeClosed && childExited)
            break;

        if (std::chrono::steady_clock::now() >= deadline)
        {
            result.timedOut = true;
            kill(-pid, SIGKILL);
            kill(pid, SIGKILL);

            if (!childExited)
            {
                while (waitpid(pid, &status, 0) == -1 && errno == EINTR)
                    ;
                childExited = true;
            }

            // Drain output written before the process group was killed.
            while (true)
            {
                char trailing[4096];
                const ssize_t bytesRead = read(pipes[0], trailing, sizeof(trailing));

                if (bytesRead > 0)
                    result.output.append(trailing, static_cast<std::size_t>(bytesRead));
                else if (bytesRead == -1 && errno == EINTR)
                    continue;
                else
                    break;
            }
            break;
        }

        const auto remaining = std::chrono::duration_cast<
            std::chrono::milliseconds>(deadline - std::chrono::steady_clock::now());
        const int pollTimeout = static_cast<int>(
            std::max<std::int64_t>(1, std::min<std::int64_t>(50, remaining.count())));
        struct pollfd descriptor = {pipes[0], POLLIN | POLLHUP, 0};

        if (!pipeClosed)
            poll(&descriptor, 1, pollTimeout);
        else
            usleep(static_cast<useconds_t>(pollTimeout * 1000));
    }

    close(pipes[0]);

    if (WIFEXITED(status))
        result.exitCode = WEXITSTATUS(status);
    else if (WIFSIGNALED(status))
        result.exitCode = 128 + WTERMSIG(status);
    else
        result.exitCode = 255;

    return result;
}

void createTestDatabase(const fs::path &path)
{
    sqlite3 *db = nullptr;

    if (sqlite3_open(path.c_str(), &db) != SQLITE_OK)
    {
        const std::string error = db ? sqlite3_errmsg(db) : "unknown error";

        if (db)
            sqlite3_close(db);

        throw std::runtime_error("Cannot create test database: " + error);
    }

    sqlite3_close(db);
}

static bool isIntegerToken(const std::string &token)
{
    if (token.empty())
        return false;

    std::size_t index = token[0] == '-' || token[0] == '+' ? 1 : 0;

    if (index == token.size())
        return false;

    for (; index < token.size(); ++index)
    {
        if (!std::isdigit(static_cast<unsigned char>(token[index])))
            return false;
    }

    return true;
}

int parseFirstInteger(const std::string &output)
{
    std::istringstream input(output);
    std::string token;

    while (input >> token)
    {
        if (isIntegerToken(token))
            return std::stoi(token);
    }

    throw std::runtime_error("No integer found in CLI output:\n" + output);
}

TestSong createScannedSong(
    TestEnvironment &environment,
    const std::string &title,
    const std::string &rank)
{
    createTestDatabase(environment.dbPath());

    const fs::path songPath = environment.musicDir() / rank / (title + ".mp3");
    fs::create_directories(songPath.parent_path());

    {
        std::ofstream file(songPath, std::ios::binary | std::ios::trunc);
        if (!file)
            throw std::runtime_error("Cannot create test song: " + songPath.string());
        file << "music-cli test fixture\n";
        if (!file.good())
            throw std::runtime_error("Cannot write test song: " + songPath.string());
    }

    const ProcessResult scan = runCli({"scan", "--yes"});
    if (scan.exitCode != 0 || scan.timedOut)
        throw std::runtime_error("Cannot scan test song:\n" + scan.output);

    const ProcessResult get = runCli({"get", title, "--id-only"});
    if (get.exitCode != 0 || get.timedOut)
        throw std::runtime_error("Cannot find scanned test song:\n" + get.output);

    return {songPath, title, rank, parseFirstInteger(get.output)};
}

std::size_t countGetRows(const std::string &output)
{
    std::istringstream input(output);
    std::string line;
    std::size_t count = 0;

    while (std::getline(input, line))
    {
        std::istringstream row(line);
        std::string firstColumn;

        if (row >> firstColumn && isIntegerToken(firstColumn))
            ++count;
    }

    return count;
}

void TestEnvironment::set(const std::string &name, const std::string &value)
{
    const char *oldValue = std::getenv(name.c_str());

    _saved.push_back({
        name,
        oldValue ? oldValue : "",
        oldValue != nullptr
    });

    if (setenv(name.c_str(), value.c_str(), 1) != 0)
        throw std::runtime_error("setenv failed: " + name);
}

TestEnvironment::TestEnvironment()
{
    char pattern[] = "/tmp/music-cli-test-XXXXXX";
    char *directory = mkdtemp(pattern);

    if (directory == nullptr)
        throw std::runtime_error("mkdtemp failed");

    _root = directory;

    fs::create_directories(musicDir());
    fs::create_directories(playlistsDir());

    const fs::path fakeBin = _root / "bin";
    fs::create_directories(fakeBin);

    // Keep cmus interactions deterministic and independent of the host machine.
    const fs::path cmusRemote = fakeBin / "cmus-remote";
    {
        std::ofstream script(cmusRemote);
        if (!script)
            throw std::runtime_error("Cannot create fake cmus-remote");

        script << "#!/bin/sh\n"
               << "if [ \"$1\" = \"-Q\" ]; then\n"
               << "  if [ -f \"$MUSIC_CLI_TEST_CMUS_RUNNING\" ]; then\n"
               << "    if [ -n \"$MUSIC_CLI_TEST_CMUS_FILE\" ]; then\n"
               << "      printf 'status playing\\nfile %s\\n' \"$MUSIC_CLI_TEST_CMUS_FILE\"\n"
               << "    fi\n"
               << "    exit 0\n"
               << "  fi\n"
               << "  exit 1\n"
               << "fi\n"
               << "if [ \"$1\" = \"-f\" ]; then\n"
               << "  [ -f \"$MUSIC_CLI_TEST_CMUS_RUNNING\" ] && exit 0\n"
               << "  exit 1\n"
               << "fi\n"
               << "exit 1\n";
    }
    fs::permissions(
        cmusRemote,
        fs::perms::owner_read | fs::perms::owner_write | fs::perms::owner_exec,
        fs::perm_options::replace);

    const char *oldPath = std::getenv("PATH");
    const std::string inheritedPath = oldPath ? oldPath : "/usr/bin:/bin";

    set("PATH", fakeBin.string() + ":" + inheritedPath);
    set("MUSIC_CLI_TEST_CMUS_RUNNING", (_root / "cmus.running").string());
    set("MUSIC_CLI_TEST_CMUS_FILE", "");

    set("MUSIC_CLI_MUSIC_DIR", musicDir().string());
    set("MUSIC_CLI_PLAYLISTS_DIR", playlistsDir().string());
    set("MUSIC_CLI_DB_PATH", dbPath().string());

    set("MUSIC_CLI_NOTIFY", "/usr/bin/echo");
    set("MUSIC_CLI_TERMINAL", "/usr/bin/echo");
}

TestEnvironment::~TestEnvironment()
{
    for (auto it = _saved.rbegin(); it != _saved.rend(); ++it)
    {
        if (it->existed)
            setenv(it->name.c_str(), it->value.c_str(), 1);
        else
            unsetenv(it->name.c_str());
    }

    std::error_code error;
    fs::remove_all(_root, error);
}

fs::path TestEnvironment::root() const         { return _root; }
fs::path TestEnvironment::musicDir() const     { return _root / "music"; }
fs::path TestEnvironment::playlistsDir() const { return _root / "playlists"; }
fs::path TestEnvironment::dbPath() const       { return _root / "music.db"; }

void TestEnvironment::setMusicDir(const fs::path &path)     { set("MUSIC_CLI_MUSIC_DIR",     path.string()); }
void TestEnvironment::setPlaylistsDir(const fs::path &path) { set("MUSIC_CLI_PLAYLISTS_DIR", path.string()); }
void TestEnvironment::setDbPath(const fs::path &path)       { set("MUSIC_CLI_DB_PATH",       path.string()); }
void TestEnvironment::setTerminalCommand(const std::string &command) { set("MUSIC_CLI_TERMINAL", command); }

void TestEnvironment::setCmusRunning(bool running, const fs::path &currentFile)
{
    const fs::path marker = _root / "cmus.running";

    if (running)
    {
        std::ofstream file(marker);
        if (!file)
            throw std::runtime_error("Cannot create fake cmus running marker");
    }
    else
    {
        std::error_code error;
        fs::remove(marker, error);
    }

    set("MUSIC_CLI_TEST_CMUS_FILE", currentFile.empty()
        ? "" : fs::absolute(currentFile).string());
}
