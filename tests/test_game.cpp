#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "../src/game.h"
#include "../src/utils.h"
#include <doctest/doctest.h>
#include <fstream>

TEST_CASE("Player::changeGold - Успешная трата золота") {
    Player p;
    bool result = p.changeGold(-20);
    CHECK(result == true);
    CHECK(p.getGold() == 30);
}

TEST_CASE("Player::changeGold - Нехватка золота") {
    Player p;
    bool result = p.changeGold(-100);
    CHECK(result == false);
    CHECK(p.getGold() == 50);
}

TEST_CASE("Shop::buy - Успешная покупка товара") {
    Player p;
    Shop s;
    bool result = s.buy(p, 1);
    CHECK(result == true);
    CHECK(p.getGold() == 20);
    CHECK(p.hasItem("Эмблема защиты") == true);
}

TEST_CASE("Shop::buy - Неверный номер товара") {
    Player p;
    Shop s;
    CHECK_THROWS_AS(s.buy(p, 99), std::out_of_range);
}

TEST_CASE("fileExists - Файл существует") {
    std::ofstream f("test_temp_file.txt");
    f << "test";
    f.close();
    CHECK(fileExists("test_temp_file.txt") == true);
    std::remove("test_temp_file.txt");
}

TEST_CASE("fileExists - Файл не существует") {
    CHECK(fileExists("несуществующий_файл_12345.txt") == false);
}