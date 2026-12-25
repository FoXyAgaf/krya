#pragma once
#include <cstddef>

namespace sorting {
enum class Task : int { Exit = 0, Static = 1, Dynamic = 2 };
enum class Answer : int { No = 0, Yes = 1 };
enum class Order { Ascending, Descending };

struct Stats {
    std::size_t comparisons{};
    std::size_t swaps{};
};

void Run();
[[nodiscard]] Task Menu();
void StaticDemo();
void DynamicDemo();
}
