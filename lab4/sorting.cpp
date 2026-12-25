#include "sorting.hpp"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <new>
#include <random>
#include <sstream>
#include <string>
#include <utility>

namespace sorting {
namespace {
using std::size_t;

// При завершении ввода возвращаем 0 для выхода.
[[nodiscard]] int ReadNumber(const int low, const int high) {
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        int value{};
        char extra{};
        if (input >> value && !(input >> extra) && value >= low && value <= high) {
            return value;
        }
        std::cout << "Введите целое число от " << low << " до " << high << ": ";
    }
    return 0;
}

void Fill(int* const a, const size_t n) {
    if (a == nullptr) return;
    static std::mt19937 engine(std::random_device{}());
    std::uniform_int_distribution<int> number(0, 99);
    for (size_t i = 0; i < n; ++i) {
        a[i] = number(engine);
    }
}

[[nodiscard]] bool Before(const int x, const int y, const Order order) {
    return order == Order::Ascending ? x < y : x > y;
}

[[nodiscard]] Stats SelectionSort(int* const a, const size_t n, const Order order) {
    Stats stats{};
    if (a == nullptr) return stats;

    for (size_t i = 0; i + 1 < n; ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < n; ++j) {
            ++stats.comparisons;
            if (Before(a[j], a[best], order)) best = j;
        }
        if (best != i) {
            std::swap(a[i], a[best]);
            ++stats.swaps;
        }
    }
    return stats;
}

[[nodiscard]] Stats BubbleSort(int* const a, const size_t n, const Order order) {
    Stats stats{};
    if (a == nullptr) return stats;

    for (size_t end = n; end > 1; --end) {
        bool changed = false;
        for (size_t j = 1; j < end; ++j) {
            ++stats.comparisons;
            if (Before(a[j], a[j - 1], order)) {
                std::swap(a[j], a[j - 1]);
                ++stats.swaps;
                changed = true;
            }
        }
        // Без обменов весь массив уже упорядочен.
        if (!changed) break;
    }
    return stats;
}

void PrintArray(const int* const a, const size_t n) {
    if (a == nullptr) return;
    for (size_t i = 0; i < n; ++i) std::cout << std::setw(3) << a[i];
}

void PrintRow(const std::string& method, const Stats stats,
              const int* const a, const size_t n) {
    std::cout << "| " << method << " | " << std::setw(19) << stats.comparisons
              << " | " << std::setw(19) << stats.swaps << " |";
    if (a != nullptr) {
        PrintArray(a, n);
        std::cout << " |";
    }
    std::cout << '\n';
}

void Compare(int* const first, int* const second, const size_t n,
             const Order order, const bool showArrays) {
    if (first == nullptr || second == nullptr) return;
    const Stats selection = SelectionSort(first, n, order);
    const Stats bubble = BubbleSort(second, n, order);

    std::cout << "| Метод     |           Сравнения |        Перестановки |";
    if (showArrays) std::cout << " Массив                        |";
    std::cout << '\n';
    PrintRow("Выбор    ", selection, showArrays ? first : nullptr, n);
    PrintRow("Пузырёк  ", bubble, showArrays ? second : nullptr, n);
}
} // namespace

void StaticDemo() {
    constexpr std::size_t n = 10;
    int first[n]{};
    int second[n]{};
    Fill(first, n);
    std::copy_n(first, n, second);
    std::cout << "Исходный массив:";
    PrintArray(first, n);
    std::cout << "\n\n1. По возрастанию\n";
    Compare(first, second, n, Order::Ascending, true);
    std::cout << "\n2. Повторно по возрастанию\n";
    Compare(first, second, n, Order::Ascending, true);
    std::cout << "\n3. По убыванию\n";
    Compare(first, second, n, Order::Descending, true);
}

void DynamicDemo() {
    std::cout << "Размер массива: ";
    const std::size_t n = ReadNumber(1, std::numeric_limits<int>::max());
    if (n == 0) return;

    // Один блок памяти для двух независимых массивов длины n.
    int* const first = new (std::nothrow) int[2 * n];
    if (first == nullptr) {
        std::cout << "Недостаточно памяти.\n";
        return;
    }
    int* const second = first + n;
    Fill(first, n);
    std::copy_n(first, n, second);
    std::cout << "По возрастанию, размер " << n << '\n';
    Compare(first, second, n, Order::Ascending, false);
    delete[] first;
}

Task Menu() {
    std::cout << "\n1. Статический массив\n2. Динамический массив\n0. Выход\nВыбор: ";
    return static_cast<Task>(ReadNumber(0, 2));
}

void Run() {
    do {
        switch (Menu()) {
            case Task::Static: StaticDemo(); break;
            case Task::Dynamic: DynamicDemo(); break;
            case Task::Exit: return;
        }
        std::cout << "\nПродолжить? (1 — да, 0 — нет): ";
    } while (static_cast<Answer>(ReadNumber(0, 1)) == Answer::Yes);
}
} // namespace sorting
