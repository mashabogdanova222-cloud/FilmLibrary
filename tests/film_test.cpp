
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include <doctest/doctest.h>
#include "film.h"
#include <limits>
#include <stdexcept>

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
