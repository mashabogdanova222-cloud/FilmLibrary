
#include <doctest/doctest.h>

#include "Catalog.h"
#include "Algorithms.h"
#include "film.h"

#include <string>
#include <algorithm>
#include <utility>
#include <sstream>

// 1. Catalog<int>: добавление, размер и доступ к элементам
TEST_CASE("Catalog<int> add and access")
{
    Catalog<int> catalog;

    catalog.add(10);
    catalog.add(20);
    catalog.add(30);

    CHECK(catalog.size() == 3);
    CHECK_FALSE(catalog.empty());
    CHECK(catalog.at(0) == 10);
    CHECK(catalog.at(1) == 20);
    CHECK(catalog.at(2) == 30);
}

// 2. Catalog<string>
TEST_CASE("Catalog<string> stores strings")
{
    Catalog<std::string> catalog;

    catalog.add("Hello");
    catalog.add("World");

    CHECK(catalog.size() == 2);
    CHECK(catalog.at(0) == "Hello");
    CHECK(catalog.at(1) == "World");
}

// 3. Catalog<Film>
TEST_CASE("Catalog<Film> stores films")
{
    Catalog<Film> catalog;

    catalog.add(Film("Interstellar", "Christopher Nolan", 2014, 169));
    catalog.add(Film("Inception", "Christopher Nolan", 2010, 148));

    CHECK(catalog.size() == 2);
    CHECK(catalog.at(0).getTitle() == "Interstellar");
    CHECK(catalog.at(1).getTitle() == "Inception");
}

// 4. Збільшення capacity
TEST_CASE("Catalog capacity grows")
{
    Catalog<int> catalog;

    CHECK(catalog.capacity() >= 4);

    for (int i = 0; i < 5; ++i)
        catalog.add(i);

    CHECK(catalog.size() == 5);
    CHECK(catalog.capacity() >= 8);

    for (int i = 5; i < 9; ++i)
        catalog.add(i);

    CHECK(catalog.size() == 9);
    CHECK(catalog.capacity() >= 16);
}

// 5. Незалежна копія контейнера
TEST_CASE("Catalog copy is independent")
{
    Catalog<int> original;
    original.add(10);
    original.add(20);

    Catalog<int> copy = original;

    REQUIRE(copy.size() == original.size());

    copy.at(0) = 100;

    CHECK(original.at(0) == 10);
    CHECK(copy.at(0) == 100);
}

// 6. Переміщення контейнера
TEST_CASE("Catalog move leaves source empty")
{
    Catalog<int> original;
    original.add(10);
    original.add(20);

    Catalog<int> moved = std::move(original);

    CHECK(moved.size() == 2);
    CHECK(moved.at(0) == 10);
    CHECK(moved.at(1) == 20);

    CHECK(original.empty());
    CHECK(original.size() == 0);
}

// 7. Range-for та findIf
TEST_CASE("Catalog supports range-for and findIf")
{
    Catalog<int> catalog;
    catalog.add(1);
    catalog.add(5);
    catalog.add(10);

    int sum = 0;

    for (int value : catalog)
        sum += value;

    CHECK(sum == 16);

    auto found = findIf(
        catalog,
        [](int value)
        {
            return value > 5;
        });

    REQUIRE(found != catalog.end());
    CHECK(*found == 10);
}

// 8. findIf без збігів
TEST_CASE("findIf returns end when no match")
{
    Catalog<int> catalog;
    catalog.add(1);
    catalog.add(2);
    catalog.add(3);

    auto found = findIf(
        catalog,
        [](int value)
        {
            return value > 100;
        });

    CHECK(found == catalog.end());
}

// 9. reduce для непорожнього контейнера
TEST_CASE("reduce sums values")
{
    Catalog<int> catalog;
    catalog.add(1);
    catalog.add(2);
    catalog.add(3);

    int result = reduce(
        catalog,
        0,
        [](int sum, int value)
        {
            return sum + value;
        });

    CHECK(result == 6);
}

// 10. reduce для порожнього контейнера
TEST_CASE("reduce handles empty catalog")
{
    Catalog<int> catalog;

    int result = reduce(
        catalog,
        100,
        [](int sum, int value)
        {
            return sum + value;
        });

    CHECK(result == 100);
}

// 11. transformTo
TEST_CASE("transformTo converts values")
{
    Catalog<int> catalog;
    catalog.add(1);
    catalog.add(2);
    catalog.add(3);

    auto result = transformTo(
        catalog,
        [](int value) -> std::string
        {
            return std::to_string(value);
        });

    REQUIRE(result.size() == 3);
    CHECK(result.at(0) == "1");
    CHECK(result.at(1) == "2");
    CHECK(result.at(2) == "3");
}

// 12. Спеціалізація bool
TEST_CASE("bool specialization prints Ukrainian values")
{
    std::ostringstream output;

    auto *oldBuffer = std::cout.rdbuf(output.rdbuf());

    printValue(true);
    printValue(false);

    std::cout.rdbuf(oldBuffer);

    CHECK(output.str() == "такні");
}
