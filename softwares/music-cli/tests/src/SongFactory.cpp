#include "SongFactory.h"
#include "SongVocabulary.h"

#include <algorithm>
#include <array>
#include <fstream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

extern unsigned int TEST_SEED;

static std::string selectRank(std::mt19937 &rng)
{
    static constexpr std::array<std::string_view, 5> ranks = {
        "SS", "S", "A", "B", "C"
    };

    std::uniform_int_distribution<std::size_t> distribution(
        0, ranks.size() - 1);

    return std::string(ranks[distribution(rng)]);
}

void SongFactory::createSongs(const std::filesystem::path &directory, std::size_t count)
{
    constexpr std::size_t ADJECTIVE_COUNT = test::adjectives.size();
    constexpr std::size_t NOUN_COUNT = test::nouns.size();
    constexpr std::size_t MAX_SONGS = ADJECTIVE_COUNT * NOUN_COUNT;

    if (count > MAX_SONGS)
        throw std::invalid_argument("Too many songs requested");

    std::filesystem::create_directories(directory);

    std::mt19937 rng(TEST_SEED);

    std::vector<std::size_t> combinations(MAX_SONGS);
    std::iota(combinations.begin(), combinations.end(), 0);
    std::shuffle(combinations.begin(), combinations.end(), rng);

    for (std::size_t i = 0; i < count; ++i)
    {
        const std::size_t index = combinations[i];

        const std::size_t adjectiveIndex = index / NOUN_COUNT;
        const std::size_t nounIndex = index % NOUN_COUNT;

        const std::string title =
            std::string(test::adjectives[adjectiveIndex]) + " " +
            std::string(test::nouns[nounIndex]);

        const std::string rank = selectRank(rng);
        const std::filesystem::path filePath =
            directory / rank / (title + ".mp3");

        std::filesystem::create_directories(filePath.parent_path());

        std::ofstream file(filePath);

        if (!file)
            throw std::runtime_error("Failed to create song: " + filePath.string());
    }
}
