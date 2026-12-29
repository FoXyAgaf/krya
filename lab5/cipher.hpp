#pragma once

#include <cstddef>
#include <vector>

namespace cipher {
constexpr int alphabet = 128;
using Keys = std::vector<int>;

struct Row {
    std::size_t count = 0;
    bool seen[alphabet]{};
    int variants = 0;
};

struct Statistics {
    Row rows[alphabet]{};
    std::size_t length = 0;
};

enum class Command : char { next = 'n', previous = 'p', quit = 'q' };

[[nodiscard]] Keys readKeys(const char* path);
[[nodiscard]] Statistics encode(const char* source, const char* destination, const Keys& keys);
void decode(const char* source, const char* destination, const Keys& keys);
void showTable(const Statistics& stats, std::size_t words);
[[nodiscard]] int run(int argc, char* argv[]);
} // namespace cipher
