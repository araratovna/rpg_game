/**
 * @file game.h
 * @brief Игрок, сцены, магазин, движок
 */

#ifndef GAME_H
#define GAME_H

#include "utils.h"
#include <map>
#include <string>
#include <vector>

/**
 * @class Player
 * @brief Игрок со здоровьем, золотом, опытом и инвентарём
 */
class Player {
  public:
    /** @brief Создаёт игрока: 100 здоровья, 50 золота, 0 опыта */
    Player();

    /** @return Текущее здоровье */
    int getHealth() const;

    /** @return Текущее золото */
    int getGold() const;

    /** @return Текущий опыт */
    int getExperience() const;

    /** @return Список предметов */
    const std::vector<std::string> &getInventory() const;

    /**
     * @brief Меняет здоровье
     * @param amount На сколько изменить (минус = урон)
     */
    void changeHealth(int amount);

    /**
     * @brief Меняет золото
     * @param amount На сколько изменить
     * @return false если золота не хватает
     */
    bool changeGold(int amount);

    /**
     * @brief Добавляет опыт игроку.
     * @param amount Количество добавляемого опыта; неположительные значения игнорируются.
     */
    void addExp(int amount);

    /**
     * @brief Добавляет предмет в инвентарь.
     * @param item Название добавляемого предмета.
     */
    void addItem(const std::string &item);

    /**
     * @brief Проверяет наличие предмета в инвентаре.
     * @param item Название искомого предмета.
     * @return true, если предмет есть у игрока.
     */
    bool hasItem(const std::string &item) const;

    /** @return Бонус к шансу от опыта (+1% за 10 опыта) */
    int expBonus() const;

    /** @brief Показывает статус на экране */
    void showStatus() const;

    /** @return true если здоровье > 0 */
    bool alive() const;

  private:
    int health_;                     
    int gold_;
    int experience_;
    std::vector<std::string> items_;
};

/** @brief Вариант выбора в сцене */
struct Choice {
    std::string text;
    int chance;
    std::string successNext;
    std::string failNext;
    int healthWin;
    int healthLose;
    int goldWin;
    int goldLose;
    int expWin;
    std::string needItem;
    int needGold;
    int needExp;
};

/** @brief Игровая сцена */
struct Scene {
    std::string id;
    std::string title;
    std::string description;
    std::vector<Choice> choices;
    bool isEnding;
    std::string endingText;
};

/**
 * @class SceneManager
 * @brief Загружает сцены из JSON и выдаёт по ID
 */
class SceneManager {
  public:
    SceneManager();

    /**
     * @brief Загружает сценарий из файла
     * @param filepath Путь к JSON
     */
    void load(const std::string &filepath);

    /**
     * @brief Перезагружает сценарий из файла.
     * @param filepath Путь к JSON.
     */
    void reload(const std::string &filepath);

    /**
     * @brief Возвращает сцену по идентификатору.
     * @param id Идентификатор сцены.
     * @return Константная ссылка на найденную сцену.
     * @throw std::out_of_range Если сцена не найдена.
     */
    const Scene &get(const std::string &id) const;

    /**
     * @brief Проверяет наличие сцены.
     * @param id Идентификатор сцены.
     * @return true, если сцена есть в загруженном сценарии.
     */
    bool exists(const std::string &id) const;

    /** @return ID первой сцены */
    std::string startId() const;

    /**
     * @brief Оставляет только доступные выборы
     * @param scene Сцена
     * @param player Игрок
     * @return Отфильтрованные выборы
     */
    std::vector<Choice> filter(const Scene &scene, const Player &player) const;

  private:
    std::map<std::string, Scene> scenes_;
    std::string startId_;
};

/** @brief Товар */
struct Goods {
    std::string name;
    std::string description;
    int price;
    int healthBonus;
    int expBonus;
};

/**
 * @class Shop
 * @brief Магазин предметов
 */
class Shop {
  public:
    Shop();

    /** @brief Показывает товары */
    void show() const;

    /**
     * @brief Покупает товар
     * @param player Кому купить
     * @param index Номер товара (с 1)
     * @return true если куплено
     */
    bool buy(Player &player, int index);

    /** @return Количество товаров */
    size_t count() const;

    /**
     * @brief Возвращает товар по индексу.
     * @param index Индекс товара, начиная с 0.
     * @return Константная ссылка на товар.
     * @throw std::out_of_range Если индекс вне диапазона.
     */
    const Goods &item(size_t index) const;

  private:
    std::vector<Goods> goods_;
};

/**
 * @class GameEngine
 * @brief Главный игровой цикл
 */
class GameEngine {
  public:
    /**
     * @brief Создаёт движок и загружает сценарий
     * @param scenarioPath Путь к JSON
     */
    explicit GameEngine(const std::string &scenarioPath);

    /** @brief Запускает игру */
    void run();

  private:
    Player player_;
    SceneManager manager_;
    Shop shop_;
    std::string path_;
    bool running_;

    /**
     * @brief Показывает сцену и обрабатывает выбор игрока.
     * @param id Идентификатор текущей сцены.
     * @return Идентификатор следующей сцены или пустую строку при завершении.
     */
    std::string playScene(const std::string &id);

    /**
     * @brief Применяет выбранное действие к состоянию игрока.
     * @param choice Выбранное действие.
     * @return Идентификатор следующей сцены после успеха или провала.
     */
    std::string applyChoice(const Choice &choice);

    /** @brief Открывает магазин и обрабатывает покупку. */
    void openShop();

    /**
     * @brief Показывает финальную сцену.
     * @param scene Финальная сцена.
     */
    void showEnd(const Scene &scene);

    /**
     * @brief Читает целое число из консоли.
     * @return Введённое число.
     * @throw std::runtime_error Если ввод не является числом.
     */
    int readNumber();

    /** @brief Очищает консоль. */
    void cls();
};

#endif
