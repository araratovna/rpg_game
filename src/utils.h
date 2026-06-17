/**
 * @file utils.h
 * @brief Утилиты: JSON, рандом, файлы
 */

#ifndef UTILS_H
#define UTILS_H

#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>

using json = nlohmann::json;

/**
 * @brief Загружает JSON из файла
 * @param filepath Путь к файлу
 * @return JSON-объект
 * @throw std::runtime_error Если файл не найден или повреждён
 */
json loadJson(const std::string &filepath);

/**
 * @brief Случайное число от 0 до 100
 * @return Число 0-100
 */
int randomPercent();

/**
 * @brief Проверяет существование файла
 * @param filepath Путь к файлу
 * @return true если файл есть
 */
bool fileExists(const std::string &filepath);

#endif