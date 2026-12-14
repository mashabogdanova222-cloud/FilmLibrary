
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include <doctest/doctest.h>
#include "film.h"
#include <limits>
#include <stdexcept>
#include "tag_list.h"
#include "tag_list_v2.h"
#include <utility>

// 1. Перевірка початкових даних
TEST_CASE("Film initial data")
{
    Film film("Interstellar", "Christopher Nolan", 2014, 169);

    CHECK(film.getTitle() == "Interstellar");
    CHECK(film.getReleaseYear() == 2014);
    CHECK(film.getDurationMinutes() == 169);
}

// 2. Успішна зміна назви
TEST_CASE("Set title successfully")
{
    Film film("Avatar", "James Cameron", 2009, 162);

    CHECK(film.setTitle("Titanic"));
    CHECK(film.getTitle() == "Titanic");
}

// 3. Відхилення порожньої назви
TEST_CASE("Reject empty title")
{
    Film film("Avatar", "James Cameron", 2009, 162);

    CHECK_FALSE(film.setTitle(""));
    CHECK(film.getTitle() == "Avatar");
}

// 4. Перевірка формату назви
TEST_CASE("Validate title format")
{
    CHECK(Film::isValidTitle("Interstellar"));
    CHECK_FALSE(Film::isValidTitle(""));
    CHECK_FALSE(Film::isValidTitle("   "));
}

// 5. Відхилення некоректного року
TEST_CASE("Reject invalid year")
{
    Film film("Avatar", "James Cameron", 2009, 162);

    CHECK_FALSE(film.setReleaseYear(1800));
    CHECK(film.getReleaseYear() == 2009);
}

// 6. Видача останньої ліцензії
TEST_CASE("Lend last license")
{
    Film film("Avatar", "James Cameron", 2009, 162);

    CHECK(film.addLicenses(1));
    CHECK(film.lendLicense());
    CHECK(film.getAvailableLicenses() == 0);
    CHECK_FALSE(film.isAvailable());
    CHECK(film.getLentOut() == 1);
}

// 7. Відмова у видачі за відсутності ліцензій
TEST_CASE("Cannot lend unavailable license")
{
    Film film("Avatar", "James Cameron", 2009, 162);

    CHECK_FALSE(film.lendLicense());
    CHECK(film.getTotalLicenses() == 0);
    CHECK(film.getAvailableLicenses() == 0);
}

// 8. Повернення ліцензії
TEST_CASE("Return license")
{
    Film film("Avatar", "James Cameron", 2009, 162);

    CHECK(film.addLicenses(2));
    CHECK(film.lendLicense());

    CHECK(film.returnLicense());
    CHECK(film.getAvailableLicenses() == 2);
}

// 9. Відмова у поверненні понад загальну кількість
TEST_CASE("Cannot return extra license")
{
    Film film("Avatar", "James Cameron", 2009, 162);

    CHECK(film.addLicenses(2));

    CHECK_FALSE(film.returnLicense());
    CHECK(film.getAvailableLicenses() == 2);
}

// 10. Відхилення переповнення кількості ліцензій
TEST_CASE("Reject license overflow")
{
    Film film("Avatar", "James Cameron", 2009, 162);

    CHECK_FALSE(film.addLicenses(std::numeric_limits<int>::max()));
    CHECK(film.getTotalLicenses() == 0);
    CHECK(film.getAvailableLicenses() == 0);
}

TEST_CASE("Film default constructor")
{
    Film film;
    CHECK(film.isValid());
}

TEST_CASE("Film shortened constructor")
{
    Film film("Interstellar");
    CHECK(film.getTitle() == "Interstellar");
    CHECK(film.isValid());
}

TEST_CASE("Film rejects invalid constructor arguments")
{
    CHECK_THROWS_AS(
        Film("", "Director", 2014, 169),
        std::invalid_argument);

    CHECK_THROWS_AS(
        Film("Film", "", 2014, 169),
        std::invalid_argument);

    CHECK_THROWS_AS(
        Film("Film", "Director", 1800, 169),
        std::invalid_argument);

    CHECK_THROWS_AS(
        Film("Film", "Director", 2014, 0),
        std::invalid_argument);
}

// 1. Глибоке копіювання TagList
TEST_CASE("TagList deep copy")
{
    TagList original;
    original.add("Actor One");
    original.add("Actor Two");

    TagList copy(original);

    CHECK(copy.size() == 2);
    CHECK(copy.at(0) == "Actor One");
    CHECK(copy.at(1) == "Actor Two");
}

// 2. Незалежність копій TagList
TEST_CASE("TagList copies are independent")
{
    TagList original;
    original.add("Actor One");

    TagList copy(original);
    original.add("Actor Two");

    CHECK(original.size() == 2);
    CHECK(copy.size() == 1);
}

// 3. Копіювальне присвоєння TagList
TEST_CASE("TagList copy assignment")
{
    TagList first;
    first.add("Actor One");

    TagList second;
    second.add("Actor Two");
    second = first;

    CHECK(second.size() == 1);
    CHECK(second.at(0) == "Actor One");
}

// 4. Самоприсвоєння TagList
TEST_CASE("TagList self assignment")
{
    TagList list;
    list.add("Actor One");

    list = list;

    CHECK(list.size() == 1);
    CHECK(list.at(0) == "Actor One");
}

// 5. Конструктор переміщення TagList
TEST_CASE("TagList move constructor")
{
    TagList original;
    original.add("Actor One");

    TagList moved(std::move(original));

    CHECK(moved.size() == 1);
    CHECK(moved.at(0) == "Actor One");
    CHECK(original.size() == 0);
}

// 6. Переміщувальне присвоєння TagList
TEST_CASE("TagList move assignment")
{
    TagList original;
    original.add("Actor One");

    TagList moved;
    moved = std::move(original);

    CHECK(moved.size() == 1);
    CHECK(moved.at(0) == "Actor One");
    CHECK(original.size() == 0);
}

// 7. Глибоке копіювання TagListV2
TEST_CASE("TagListV2 deep copy")
{
    TagListV2 original;
    original.add("Actor One");
    original.add("Actor Two");

    TagListV2 copy(original);

    CHECK(copy.size() == 2);
    CHECK(copy.at(0) == "Actor One");
    CHECK(copy.at(1) == "Actor Two");
}

// 8. Незалежність копій TagListV2
TEST_CASE("TagListV2 copies are independent")
{
    TagListV2 original;
    original.add("Actor One");

    TagListV2 copy(original);
    original.add("Actor Two");

    CHECK(original.size() == 2);
    CHECK(copy.size() == 1);
}

// 9. Копіювальне присвоєння TagListV2
TEST_CASE("TagListV2 copy assignment")
{
    TagListV2 first;
    first.add("Actor One");

    TagListV2 second;
    second.add("Actor Two");
    second = first;

    CHECK(second.size() == 1);
    CHECK(second.at(0) == "Actor One");
}

// 10. Самоприсвоєння TagListV2
TEST_CASE("TagListV2 self assignment")
{
    TagListV2 list;
    list.add("Actor One");

    list = list;

    CHECK(list.size() == 1);
    CHECK(list.at(0) == "Actor One");
}

// 11. Конструктор переміщення TagListV2
TEST_CASE("TagListV2 move constructor")
{
    TagListV2 original;
    original.add("Actor One");

    TagListV2 moved(std::move(original));

    CHECK(moved.size() == 1);
    CHECK(moved.at(0) == "Actor One");
    CHECK(original.size() == 0);
}

// 12. Переміщувальне присвоєння TagListV2
TEST_CASE("TagListV2 move assignment")
{
    TagListV2 original;
    original.add("Actor One");

    TagListV2 moved;
    moved = std::move(original);

    CHECK(moved.size() == 1);
    CHECK(moved.at(0) == "Actor One");
    CHECK(original.size() == 0);
}

// 13. Копіювання Film разом зі списком акторів
TEST_CASE("Film copy includes independent actors")
{
    Film original("Avatar", "James Cameron", 2009, 162);
    original.addActor("Actor One");

    Film copy(original);
    original.addActor("Actor Two");

    CHECK(copy.getActors().size() == 1);
    CHECK(copy.getActors().at(0) == "Actor One");
    CHECK(original.getActors().size() == 2);
}

// 14. Переміщення Film разом зі списком акторів
TEST_CASE("Film move includes actors")
{
    Film original("Avatar", "James Cameron", 2009, 162);
    original.addActor("Actor One");

    Film moved(std::move(original));

    CHECK(moved.getActors().size() == 1);
    CHECK(moved.getActors().at(0) == "Actor One");
    CHECK(original.getActors().size() == 0);
}
