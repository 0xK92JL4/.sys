/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Output.h                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:37:15 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/22 13:55:01 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include <cstdio>
#include <string>
#include <vector>

class Output
{
    private:
        enum class Level
        {
            Info,
            Ok,
            Warn,
            Error
        };

        struct Entry
        {
            Level level;
            std::string text;
        };

        static bool _quiet;
        static bool _notify;
        static std::string _title;
        static std::vector<Entry> _entries;

        Output() = delete;
        static void print(std::FILE *stream, const char *color, const char *symbol, const std::string &message);
        static void emit(Level level, const std::string &message);
        static void printEntry(const Entry &entry);
        static std::string plain(const Entry &entry);
        static bool send(const std::string &body, bool critical);

    public:
        static void setQuiet(bool quiet);

        static void setNotify(bool enabled, const std::string &title);
        static bool notifying();
        static void flushNotification();

        static void info(const std::string &message);
        static void ok(const std::string &message);
        static void warn(const std::string &message);
        static void error(const std::string &message);
};
