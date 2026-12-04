#pragma once

#include <chrono>
#include <filesystem>
#include <string>
#include <vector>

#include <doctest/doctest.h>

#ifndef MUSIC_CLI_TEST_BIN
#error "MUSIC_CLI_TEST_BIN must be defined"
#endif

namespace fs = std::filesystem;

struct ProcessResult
{
    int exitCode;
    std::string output;
    bool timedOut = false;
};

ProcessResult runCli(
    const std::vector<std::string> &args,
    std::chrono::milliseconds timeout = std::chrono::seconds(10));

struct TestSong
{
    fs::path path;
    std::string title;
    std::string rank;
    int id;
};

void createTestDatabase(const fs::path &path);
TestSong createScannedSong(
    class TestEnvironment &environment,
    const std::string &title,
    const std::string &rank);
int parseFirstInteger(const std::string &output);
std::size_t countGetRows(const std::string &output);

class TestEnvironment
{
    private:
        struct SavedEnv
        {
            std::string name;
            std::string value;
            bool existed;
        };

        fs::path _root;
        std::vector<SavedEnv> _saved;

        void set(const std::string &name, const std::string &value);

    public:
        TestEnvironment();
        TestEnvironment(const TestEnvironment &) = delete;
        TestEnvironment &operator=(const TestEnvironment &) = delete;
        ~TestEnvironment();

        fs::path root() const;
        fs::path musicDir() const;
        fs::path playlistsDir() const;
        fs::path dbPath() const;

        void setMusicDir(const fs::path &path);
        void setPlaylistsDir(const fs::path &path);
        void setDbPath(const fs::path &path);
        void setTerminalCommand(const std::string &command);
        void setCmusRunning(bool running, const fs::path &currentFile = {});
};

#define CHECK_CLI_REJECTS(...)                                  \
    do                                                          \
    {                                                           \
        TestEnvironment environment;                            \
        const ProcessResult result = runCli({__VA_ARGS__});     \
        CHECK_MESSAGE(result.exitCode != 0, result.output);     \
        CHECK_FALSE(result.timedOut);                            \
    } while (false)
