/**
@file main.cpp
@brief Точка входа
*/
#include "game.h"
#include <iostream>
#include <limits>
#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char *argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        std::string path = "scenario.json";
        if (argc > 1)
            path = argv[1];

        GameEngine game(path);
        game.run();
        
        std::cout << "\nНажмите Enter для выхода... ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
        
    } catch (const std::exception &e) {
        std::cerr << "\nКритическая ошибка: " << e.what() << "\n";
        std::cout << "Нажмите Enter для выхода... ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
        return 1;
    }
    return 0;
}