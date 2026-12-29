#include <iostream>
#include <Windows.h>
namespace {
const int midnight = 0;
const int morning = 5;
const int noon = 12;
const int evening = 18;
const int hoursPerDay = 24;
const int minutesPerHour = 60;
const int wholeHour = 0;
const int decimalBase = 10;
const int singular = 1;
const int fewStart = 2;
const int fewEnd = 4;
const int exceptionStart = 11;
const int exceptionEnd = 14;

void printMinutes(int minutes) {
    const int digit = minutes % decimalBase;
    std::cout << minutes;
    // У чисел от 11 до 14 окончание не зависит от последней цифры.
    if (minutes >= exceptionStart && minutes <= exceptionEnd) {
        std::cout << " минут";
    } else if (digit == singular) {
        std::cout << " минута";
    } else if (digit >= fewStart && digit <= fewEnd) {
        std::cout << " минуты";
    } else {
        std::cout << " минут";
    }
}

void printPeriod(int hour) {
    if (hour < morning) {
        std::cout << " ночи";
    } else if (hour < noon) {
        std::cout << " утра";
    } else if (hour < evening) {
        std::cout << " дня";
    } else {
        std::cout << " вечера";
    }
}
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    int hour, minutes;
    if (!(std::cin >> hour >> minutes) ||
        hour < midnight || hour >= hoursPerDay ||
        minutes < wholeHour || minutes >= minutesPerHour) {
        std::cout << "введены недопустимые данные\n";
        return 0;
    }

    if (hour == midnight && minutes == wholeHour) {
        std::cout << "полночь\n";
        return 0;
    }
    if (hour == noon && minutes == wholeHour) {
        std::cout << "полдень\n";
        return 0;
    }

    // Сохраняем исходный час для определения части суток.
    int displayHour = hour % noon;
    if (displayHour == midnight) {
        displayHour = noon;
    }

    std::cout << displayHour;
    if (displayHour == singular) {
        std::cout << " час";
    } else if (displayHour <= fewEnd) {
        std::cout << " часа";
    } else {
        std::cout << " часов";
    }

    if (minutes != wholeHour) {
        std::cout << ' ';
        printMinutes(minutes);
    }
    printPeriod(hour);
    if (minutes == wholeHour) {
        std::cout << " ровно";
    }
    std::cout << '\n';
    return 0;
}
