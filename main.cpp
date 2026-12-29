#include "cipher.hpp"
#include <Windows.h>
int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    return cipher::run(argc, argv);
}