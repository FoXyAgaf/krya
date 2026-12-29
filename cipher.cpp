#include "cipher.hpp"

#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace cipher {
namespace {
constexpr int pageSize = 5;

[[nodiscard]] int ascii(const char value) {
    const int code = static_cast<unsigned char>(value);
    if (code >= alphabet) {
        throw std::runtime_error("Обнаружен символ вне ASCII.");
    }
    return code;
}

void record(Statistics& stats, const int original, const int encrypted) {
    Row& row = stats.rows[original];
    ++stats.length;
    ++row.count;
    if (!row.seen[encrypted]) {
        row.seen[encrypted] = true;
        ++row.variants;
    }
}

// При обратном преобразовании статистика не собирается.
void processFile(const char* source, const char* destination, const Keys& keys,
               Statistics* stats) {
    if (keys.empty()) {
        throw std::runtime_error("В блокноте нет слов.");
    }
    std::ifstream input(source, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Не удалось открыть файл для чтения.");
    }
    std::ofstream output(destination, std::ios::binary | std::ios::trunc);
    if (!output) {
        input.close();
        throw std::runtime_error("Не удалось открыть файл для записи.");
    }

    char buffer[4096];
    std::size_t position = 0;
    while (input.read(buffer, sizeof buffer) || input.gcount() > 0) {
        const auto size = input.gcount();
        for (std::streamsize i = 0; i < size; ++i) {
            const int code = ascii(buffer[i]);
            const int key = keys[position];
            const int shift = stats ? key : alphabet - key;
            const int result = (code + shift) % alphabet;
            if (stats) {
                record(*stats, code, result);
            }
            buffer[i] = static_cast<char>(result);
            position = (position + 1) % keys.size();
        }
        // В шифротексте возможен нулевой байт, поэтому strlen здесь неприменима.
        if (!output.write(buffer, size)) {
            break;
        }
    }
    const bool success = input.eof() && !input.bad();
    input.close();
    output.close();
    if (!success || !output) {
        throw std::runtime_error("Ошибка чтения или записи файла.");
    }
}

void printRow(const int code, const Row& row) {
    const char symbol[] = {static_cast<char>(code), '\0'};
    const char* label = symbol;
    switch (code) {
    case ' ': label = "SPACE"; break;
    case '\n': label = "\\n"; break;
    case '\r': label = "\\r"; break;
    case '\t': label = "\\t"; break;
    case 0: label = "NUL"; break;
    case 127: label = "DEL"; break;
    default:
        if (code < 32) {
            label = "CTRL";
        }
    }
    std::cout << std::setw(6) << label << std::setw(8) << code
              << std::setw(13) << row.count << std::setw(13) << row.variants << '\n';
}

void checkPaths(char* paths[]) {
    namespace fs = std::filesystem;
    for (int i = 1; i <= 4; ++i) {
        const bool exists = fs::exists(paths[i]);
        if (i > 2 && fs::is_symlink(paths[i])) {
            throw std::runtime_error("Выходной файл не должен быть символьной ссылкой.");
        }
        if ((i <= 2 || exists) && !fs::is_regular_file(paths[i])) {
            throw std::runtime_error("Проверьте пути к файлам.");
        }
        if (i <= 2) {
            continue;
        }
        for (int j = 1; j < i; ++j) {
            if (fs::weakly_canonical(fs::absolute(paths[i])) ==
                    fs::weakly_canonical(fs::absolute(paths[j])) ||
                (exists && fs::exists(paths[j]) && fs::equivalent(paths[i], paths[j]))) {
                throw std::runtime_error("Выходные пути должны быть отдельными.");
            }
        }
    }
}
} // namespace

Keys readKeys(const char* const path) {
    std::ifstream book(path, std::ios::binary);
    if (!book) {
        throw std::runtime_error("Не удалось открыть блокнот.");
    }
    Keys keys;
    int sum = 0;
    bool inWord = false;
    char ch{};
    while (book.get(ch)) {
        const int code = ascii(ch);
        if (std::isalnum(code)) {
            sum = (sum + code) % alphabet;
            inWord = true;
        } else if (inWord) {
            keys.push_back(sum);
            sum = 0;
            inWord = false;
        }
    }
    const bool success = book.eof() && !book.bad();
    book.close();
    if (!success) {
        throw std::runtime_error("Ошибка чтения блокнота.");
    }
    if (inWord) {
        keys.push_back(sum);
    }
    return keys;
}

Statistics encode(const char* const source, const char* const destination, const Keys& keys) {
    Statistics stats{};
    processFile(source, destination, keys, &stats);
    return stats;
}

void decode(const char* const source, const char* const destination, const Keys& keys) {
    processFile(source, destination, keys, nullptr);
}

void showTable(const Statistics& stats, const std::size_t words) {
    int codes[alphabet]{};
    int count = 0;
    for (int i = 0; i < alphabet; ++i) {
        if (stats.rows[i].count > 0) {
            codes[count++] = i;
        }
    }
    std::cout << "Слов в блокноте — " << words << ", длина текста — " << stats.length << '\n';
    int start = 0;
    while (count > 0) {
        std::cout << "\nСтраница " << start / pageSize + 1 << " из "
                  << (count + pageSize - 1) / pageSize
                  << "\nСимвол   ASCII   Вхождений    Вариантов\n";
        for (int i = start; i < count && i < start + pageSize; ++i) {
            printRow(codes[i], stats.rows[codes[i]]);
        }
        std::cout << "n — дальше, p — назад, q — выход > ";
        char line[128]{};
        if (!std::cin.getline(line, sizeof line)) {
            return;
        }
        if (std::strlen(line) != 1) {
            continue;
        }
        const char command = line[0];
        switch (static_cast<Command>(command)) {
        case Command::next:
            if (start + pageSize < count) {
                start += pageSize;
            }
            break;
        case Command::previous:
            if (start > 0) {
                start -= pageSize;
            }
            break;
        case Command::quit:
            return;
        default:
            std::cout << "Неизвестная команда.\n";
        }
    }
}

int run(const int argc, char* argv[]) {
    if (argc != 5) {
        std::cerr << "Запуск: app input.txt book.txt encrypted.bin decoded.txt\n";
        return 1;
    }
    try {
        checkPaths(argv);
        const Keys keys = readKeys(argv[2]);
        const Statistics stats = encode(argv[1], argv[3], keys);
        decode(argv[3], argv[4], keys);
        showTable(stats, keys.size());
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
} // namespace cipher
