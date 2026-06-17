/**
 * @file utils.cpp
 * @brief Реализация утилит
 */

#include "utils.h"
#include <fstream>
#include <random>

json loadJson(const std::string &filepath) {
    if (!fileExists(filepath)) {
        throw std::runtime_error("Файл не найден: " + filepath);
    }
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть: " + filepath);
    }
    json data;
    try {
        file >> data;
    } catch (const json::exception &e) {
        throw std::runtime_error(std::string("Ошибка JSON: ") + e.what());
    }
    return data;
}

bool fileExists(const std::string &filepath) {
    std::ifstream file(filepath);
    return file.good();
}

int randomPercent() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dist(0, 100);
    return dist(gen);
}