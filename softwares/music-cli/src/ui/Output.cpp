/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Output.cpp                                             ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:37:27 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/24 17:28:36 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "ui/Output.h"

#include "config/config.h"
#include "core/Process.h"
#include "ui/Color.h"

#include <cstdlib>

namespace
{
    std::string escapeMarkup(const std::string &text)
    {
        std::string result;

        for (char c : text)
        {
            if (c == '&')
            {
                result += "&amp;";
            }
            else if (c == '<')
            {
                result += "&lt;";
            }
            else if (c == '>')
            {
                result += "&gt;";
            }
            else
            {
                result += c;
            }
        }
        return result;
    }
}

bool Output::_quiet = false;
bool Output::_notify = false;
std::string Output::_title;
std::vector<Output::Entry> Output::_entries;

void Output::setQuiet(bool quiet)
{
    _quiet = quiet;
}

void Output::print(std::FILE *stream, const char *color, const char *symbol, const std::string &message)
{
    if (stream == stderr)
        std::fflush(stdout);

    if (*symbol == '\0')
    {
        std::fprintf(stream, "%s\n", message.c_str());
        return;
    }

    std::string coloredSymbol = Color::paint(symbol, color, stream);
    std::fprintf(stream, "%s %s\n", coloredSymbol.c_str(), message.c_str());
}

void Output::info(const std::string &message)
{
    if (!_quiet)
    {
        emit(Level::Info, message);
    }
}

void Output::ok(const std::string &message)
{
    if (!_quiet)
    {
        emit(Level::Ok, message);
    }
}

void Output::warn(const std::string &message)
{
    if (!_quiet)
    {
        emit(Level::Warn, message);
    }
}

void Output::error(const std::string &message)
{
    emit(Level::Error, message);
}

void Output::emit(Level level, const std::string &message)
{
    Entry entry{level, message};

    if (_notify)
    {
        _entries.push_back(entry);
        return;
    }
    printEntry(entry);
}

void Output::printEntry(const Entry &entry)
{
    switch (entry.level)
    {
        case Level::Info:
            print(stdout, "", "", entry.text);
            break;
        case Level::Ok:
            print(stdout, Color::green().c_str(), "✓", entry.text);
            break;
        case Level::Warn:
            print(stdout, Color::yellow().c_str(), "!", entry.text);
            break;
        case Level::Error:
            print(stderr, Color::red().c_str(), "✗", entry.text);
            break;
    }
}

std::string Output::plain(const Entry &entry)
{
    switch (entry.level)
    {
        case Level::Ok:
            return "✓ " + entry.text;
        case Level::Warn:
            return "! " + entry.text;
        case Level::Error:
            return "✗ " + entry.text;
        case Level::Info:
            break;
    }
    return entry.text;
}

bool Output::send(const std::string &body, bool critical)
{
    return Process::run({
        Config::notify(),
        "-u",
        critical ? "critical" : "normal",
        "-a",
        "music-cli",
        "--",
        _title,
        body
    }, true) == 0;
}

void Output::setNotify(bool enabled, const std::string &title)
{
    static bool registered = false;

    _notify = enabled;
    _title = title;
    if (enabled && !registered)
    {
        std::atexit(flushNotification);
        registered = true;
    }
}

bool Output::notifying()
{
    return _notify;
}

void Output::flushNotification()
{
    std::vector<Entry> entries;
    std::string body;
    bool critical = false;

    if (!_notify || _entries.empty())
    {
        return;
    }
    entries.swap(_entries);

    for (const Entry &entry : entries)
    {
        body += (body.empty() ? "" : "\n") + escapeMarkup(plain(entry));
        critical = critical || entry.level == Level::Error;
    }
    if (!send(body, critical))
    {
        _notify = false;
        for (const Entry &entry : entries)
        {
            printEntry(entry);
        }
    }
}
