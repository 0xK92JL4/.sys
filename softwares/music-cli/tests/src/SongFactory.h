#pragma once

#include <cstddef>
#include <filesystem>

class SongFactory
{
    public:
        static void createSongs(const std::filesystem::path &directory, std::size_t count);
};
