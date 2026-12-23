#include <exception>
#include <iostream>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include "Menu.h"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        Menu("te_dhenat").nis();
    } catch (const std::exception& gabimi) {
        std::cerr << "Programi nuk mund të niset: " << gabimi.what() << '\n';
        return 1;
    }
    return 0;
}
