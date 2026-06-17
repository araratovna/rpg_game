/**
 * @file game.cpp
 * @brief Реализация игры
 */

#include "game.h"
#include <algorithm>
#include <iostream>

Player::Player() : health_(100), gold_(50), experience_(0) {}

int Player::getHealth() const { return health_; }
int Player::getGold() const { return gold_; }
int Player::getExperience() const { return experience_; }
const std::vector<std::string> &Player::getInventory() const { return items_; }

void Player::changeHealth(int amount) {
    health_ += amount;
    if (health_ < 0)
        health_ = 0;
    if (health_ > 100)
        health_ = 100;
}

bool Player::changeGold(int amount) {
    if (amount < 0 && gold_ + amount < 0)
        return false;
    gold_ += amount;
    return true;
}

void Player::addExp(int amount) {
    if (amount > 0)
        experience_ += amount;
}

void Player::addItem(const std::string &item) { items_.push_back(item); }

bool Player::hasItem(const std::string &item) const {
    return std::find(items_.begin(), items_.end(), item) != items_.end();
}

int Player::expBonus() const { return experience_ / 10; }

bool Player::alive() const { return health_ > 0; }

void Player::showStatus() const {
    std::cout << "\n+----------------------------------+\n";
    std::cout << "|  ЗДОРОВЬЕ: " << health_ << "/100\n";
    std::cout << "|  ЗОЛОТО:   " << gold_ << "\n";
    std::cout << "|  ОПЫТ:     " << experience_ << " (+" << expBonus() << "%)\n";
    std::cout << "|  ВЕЩИ:     ";
    if (items_.empty()) {
        std::cout << "пусто\n";
    } else {
        for (size_t i = 0; i < items_.size(); ++i) {
            std::cout << items_[i];
            if (i + 1 < items_.size())
                std::cout << ", ";
        }
        std::cout << "\n";
    }
    std::cout << "+----------------------------------+\n";
}

SceneManager::SceneManager() : startId_("start") {}

void SceneManager::load(const std::string &filepath) {
    scenes_.clear();
    json data = loadJson(filepath);
    if (!data.contains("scenes") || !data["scenes"].is_object()) {
        throw std::runtime_error("В JSON нет 'scenes'");
    }
    for (auto &[key, value] : data["scenes"].items()) {
        Scene s;
        s.id = key;
        s.title = value.value("title", "Без названия");
        s.description = value.value("description", "");
        s.isEnding = value.value("is_ending", false);
        s.endingText = value.value("ending_text", "");
        if (value.contains("choices") && value["choices"].is_array()) {
            for (const auto &c : value["choices"]) {
                Choice ch;
                ch.text = c.value("text", "Выбор");
                ch.chance = c.value("chance", 50);
                ch.successNext = c.value("success", "");
                ch.failNext = c.value("fail", "");
                ch.healthWin = c.value("health_win", 0);
                ch.healthLose = c.value("health_lose", 0);
                ch.goldWin = c.value("gold_win", 0);
                ch.goldLose = c.value("gold_lose", 0);
                ch.expWin = c.value("exp", 0);
                ch.needItem = c.value("need_item", "");
                ch.needGold = c.value("need_gold", 0);
                ch.needExp = c.value("need_exp", 0);
                s.choices.push_back(ch);
            }
        }
        scenes_[key] = s;
    }
    if (!exists(startId_)) {
        throw std::runtime_error("Нет сцены 'start'");
    }
    std::cout << "Загружено сцен: " << scenes_.size() << "\n";
}

void SceneManager::reload(const std::string &filepath) {
    std::cout << "\nПерезагрузка...\n";
    load(filepath);
    std::cout << "Готово!\n\n";
}

const Scene &SceneManager::get(const std::string &id) const {
    auto it = scenes_.find(id);
    if (it == scenes_.end())
        throw std::out_of_range("Сцена не найдена: " + id);
    return it->second;
}

bool SceneManager::exists(const std::string &id) const { return scenes_.find(id) != scenes_.end(); }

std::string SceneManager::startId() const { return startId_; }

std::vector<Choice> SceneManager::filter(const Scene &scene, const Player &player) const {
    std::vector<Choice> result;
    for (const auto &c : scene.choices) {
        bool ok = true;
        if (c.needGold > 0 && player.getGold() < c.needGold)
            ok = false;
        if (c.needExp > 0 && player.getExperience() < c.needExp)
            ok = false;
        if (!c.needItem.empty() && !player.hasItem(c.needItem))
            ok = false;
        if (ok)
            result.push_back(c);
    }
    return result;
}

Shop::Shop() {
    goods_.push_back({"Эмблема защиты", "+20 здоровья", 30, 20, 0});
    goods_.push_back({"Книга мудрости", "+15 опыта", 25, 0, 15});
    goods_.push_back({"Зелье лечения", "+40 здоровья", 15, 40, 0});
    goods_.push_back({"Карта леса", "Открывает тайные пути, +10 опыта", 20, 0, 10});
    goods_.push_back({"Магический амулет", "+30 здоровья, +10 опыта", 50, 30, 10});
}

void Shop::show() const {
    std::cout << "\n+----------- МАГАЗИН -----------+\n";
    for (size_t i = 0; i < goods_.size(); ++i) {
        std::cout << "[" << (i + 1) << "] " << goods_[i].name << " — " << goods_[i].price
                  << " золота\n";
        std::cout << "    " << goods_[i].description << "\n";
    }
    std::cout << "[0] Выйти\n";
    std::cout << "+-------------------------------+\n";
}

bool Shop::buy(Player &player, int index) {
    size_t idx = static_cast<size_t>(index - 1);
    if (idx >= goods_.size())
        throw std::out_of_range("Неверный номер товара");
    const Goods &g = goods_[idx];
    if (player.getGold() < g.price)
        throw std::runtime_error("Недостаточно золота");
    player.changeGold(-g.price);
    player.addItem(g.name);
    if (g.healthBonus > 0)
        player.changeHealth(g.healthBonus);
    if (g.expBonus > 0)
        player.addExp(g.expBonus);
    return true;
}

size_t Shop::count() const { return goods_.size(); }

const Goods &Shop::item(size_t index) const {
    if (index >= goods_.size())
        throw std::out_of_range("Индекс вне диапазона");
    return goods_[index];
}

GameEngine::GameEngine(const std::string &scenarioPath) : path_(scenarioPath), running_(true) {
    manager_.load(scenarioPath);
}

void GameEngine::run() {
    std::string current = manager_.startId();
    while (running_ && player_.alive()) {
        try {
            current = playScene(current);
        } catch (const std::exception &e) {
            std::cerr << "\nОшибка: " << e.what() << "\n";
            std::cout << "Нажмите Enter...";
            std::cin.get();
        }
    }
    if (!player_.alive())
        std::cout << "\nВы погибли. Конец игры.\n";
}

std::string GameEngine::playScene(const std::string &id) {
    const Scene &scene = manager_.get(id);
    if (scene.isEnding) {
        showEnd(scene);
        running_ = false;
        return "";
    }
    cls();
    std::cout << "\n========== " << scene.title << " ==========\n\n";
    std::cout << scene.description << "\n\n";
    player_.showStatus();

    auto choices = manager_.filter(scene, player_);
    if (choices.empty()) {
        std::cout << "\nНет доступных действий.\n";
        running_ = false;
        return "";
    }

    std::cout << "\nВыберите действие:\n";
    for (size_t i = 0; i < choices.size(); ++i) {
        std::cout << "  [" << (i + 1) << "] " << choices[i].text;
        std::cout << " (шанс: " << choices[i].chance << "%";
        if (player_.expBonus() > 0)
            std::cout << " +" << player_.expBonus() << "%";
        std::cout << ")\n";
    }
    std::cout << "\n  [S] Магазин  [R] Перезагрузить  [Q] Выйти\n";
    std::cout << "\nВаш выбор: ";

    std::string input;
    std::getline(std::cin, input);

    if (input == "S" || input == "s") {
        openShop();
        return id;
    }
    if (input == "R" || input == "r") {
        manager_.reload(path_);
        return manager_.startId();
    }
    if (input == "Q" || input == "q") {
        running_ = false;
        return "";
    }

    int num;
    try {
        num = std::stoi(input);
    } catch (const std::exception &) {
        throw std::runtime_error("Неверный ввод");
    }
    if (num < 1 || num > static_cast<int>(choices.size())) {
        throw std::out_of_range("Неверный номер действия");
    }
    return applyChoice(choices[num - 1]);
}

std::string GameEngine::applyChoice(const Choice &choice) {
    int chance = choice.chance + player_.expBonus();
    if (chance > 100)
        chance = 100;
    int roll = randomPercent();
    std::cout << "\nБросок: " << roll << " (нужно ≤ " << chance << ")\n";
    if (roll <= chance) {
        std::cout << "УСПЕХ!\n";
        player_.changeHealth(choice.healthWin);
        player_.changeGold(choice.goldWin);
        player_.addExp(choice.expWin);
        std::cout << "Нажмите Enter...";
        std::cin.get();
        return choice.successNext;
    } else {
        std::cout << "ПРОВАЛ!\n";
        player_.changeHealth(choice.healthLose);
        player_.changeGold(choice.goldLose);
        std::cout << "Нажмите Enter...";
        std::cin.get();
        return choice.failNext;
    }
}

void GameEngine::openShop() {
    cls();
    shop_.show();
    std::cout << "\nУ вас " << player_.getGold() << " золота\n";
    std::cout << "Выбор (0=выход): ";
    int c = readNumber();
    if (c == 0)
        return;
    try {
        shop_.buy(player_, c);
        std::cout << "Куплено!\n";
    } catch (const std::exception &e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
    std::cout << "Нажмите Enter...";
    std::cin.get();
}

void GameEngine::showEnd(const Scene &scene) {
    cls();
    std::cout << "\n========== КОНЕЦ ИГРЫ ==========\n\n";
    std::cout << scene.endingText << "\n\n";
    player_.showStatus();
    std::cout << "\nСпасибо за игру!\n";
}

int GameEngine::readNumber() {
    std::string line;
    std::getline(std::cin, line);
    try {
        return std::stoi(line);
    } catch (const std::exception &) {
        throw std::runtime_error("Неверный ввод числа");
    }
}

void GameEngine::cls() {
#ifdef _WIN32
    system("cls");
#endif
}
