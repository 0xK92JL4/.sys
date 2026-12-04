/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Matcher.cpp                                            ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:01:05 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/24 14:39:55 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "services/Matcher.h"

#include <algorithm>

namespace
{
    enum Tier
    {
        Exact,
        Prefix,
        Substring,
        Fuzzy
    };

    struct Candidate
    {
        Tier tier;
        std::size_t cost;
        std::size_t length;
        const Song *song;
    };

    // Latin-1 letters U+00C0..U+00FF in code point order. nullptr = keep the character as is.
    static const char *const LATIN1_BASE[64] = {
        "a", "a", "a", "a", "a", "a", "ae", "c", "e", "e", "e", "e", "i", "i", "i", "i",
        "d", "n", "o", "o", "o", "o", "o", nullptr, "o", "u", "u", "u", "u", "y", nullptr, "ss",
        "a", "a", "a", "a", "a", "a", "ae", "c", "e", "e", "e", "e", "i", "i", "i", "i",
        "d", "n", "o", "o", "o", "o", "o", nullptr, "o", "u", "u", "u", "u", "y", nullptr, "y"
    };

    // Lowercases and strips accents from UTF-8 text ("Été" -> "ete"), so matching ignores both.
    std::string fold(const std::string &text)
    {
        std::string result;

        for (std::size_t i = 0; i < text.size(); ++i)
        {
            unsigned char c = static_cast<unsigned char>(text[i]);
            unsigned char next = i + 1 < text.size() ? static_cast<unsigned char>(text[i + 1]) : 0;

            if (c == 0xC3 && next >= 0x80 && next <= 0xBF && LATIN1_BASE[next - 0x80] != nullptr)
            {
                result += LATIN1_BASE[next - 0x80];
                ++i;
            }
            else if (c == 0xC5 && (next == 0x92 || next == 0x93)) // Œ œ
            {
                result += "oe";
                ++i;
            }
            else if (c == 0xC5 && next == 0xB8) // Ÿ
            {
                result += "y";
                ++i;
            }
            else if ((c == 0xCC && next >= 0x80 && next <= 0xBF) || (c == 0xCD && next >= 0x80 && next <= 0xAF))
            {
                ++i; // combining accent (a decomposed "é" is "e" + U+0301)
            }
            else
            {
                result += static_cast<char>(c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c);
            }
        }
        return result;
    }

    std::size_t levenshtein(const std::string &a, const std::string &b)
    {
        std::vector<std::size_t> previous(b.size() + 1);
        std::vector<std::size_t> current(b.size() + 1);

        for (std::size_t j = 0; j <= b.size(); ++j)
        {
            previous[j] = j;
        }
        for (std::size_t i = 1; i <= a.size(); ++i)
        {
            current[0] = i;
            for (std::size_t j = 1; j <= b.size(); ++j)
            {
                std::size_t substitution = previous[j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1);

                current[j] = std::min({previous[j] + 1, current[j - 1] + 1, substitution});
            }
            std::swap(previous, current);
        }
        return previous[b.size()];
    }

    Candidate rate(const Song &song, const std::string &needle)
    {
        std::string haystack = fold(Matcher::title(song.name));
        Candidate candidate{Fuzzy, 0, haystack.size(), &song};

        if (haystack == needle)
        {
            candidate.tier = Exact;
        }
        else if (haystack.compare(0, needle.size(), needle) == 0)
        {
            candidate.tier = Prefix;
        }
        else if (haystack.find(needle) != std::string::npos)
        {
            candidate.tier = Substring;
        }
        else
        {
            candidate.cost = std::min(levenshtein(needle, haystack),
                                      levenshtein(needle, haystack.substr(0, needle.size())));
        }
        return candidate;
    }

    bool closer(const Candidate &a, const Candidate &b)
    {
        if (a.tier != b.tier)
        {
            return a.tier < b.tier;
        }
        if (a.cost != b.cost)
        {
            return a.cost < b.cost;
        }
        if (a.length != b.length)
        {
            return a.length < b.length;
        }
        if (a.song->name != b.song->name)
        {
            return a.song->name < b.song->name;
        }
        return a.song->id < b.song->id;
    }
}

std::string Matcher::title(const std::string &name)
{
    static const std::string EXTENSION = ".mp3";

    if (name.size() > EXTENSION.size() && fold(name.substr(name.size() - EXTENSION.size())) == EXTENSION)
    {
        return name.substr(0, name.size() - EXTENSION.size());
    }
    return name;
}

std::vector<Song> Matcher::find(const std::vector<Song> &songs, const std::string &query, std::size_t limit)
{
    std::string needle = fold(query);
    std::vector<Candidate> candidates;
    std::vector<Song> result;

    for (const Song &song : songs)
    {
        candidates.push_back(rate(song, needle));
    }
    std::sort(candidates.begin(), candidates.end(), closer);

    for (std::size_t i = 0; i < candidates.size() && i < limit; ++i)
    {
        result.push_back(*candidates[i].song);
    }
    return result;
}

bool Matcher::isClose(const Song &song, const std::string &query)
{
    std::string needle = fold(query);
    Candidate candidate = rate(song, needle);

    return candidate.tier != Fuzzy || candidate.cost <= std::max<std::size_t>(1, needle.size() / 4);
}
