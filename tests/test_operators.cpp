
#include <doctest/doctest.h>

#include "Money.h"
#include "film.h"

#include <algorithm>
#include <set>
#include <vector>

// Перевірка бінарного додавання
TEST_CASE("Money addition")
{
    Money a(125, 50);
    Money b(89, 75);

    Money result = a + b;

    CHECK(result.getCents() == 21525);
}

// Перевірка комутативності додавання
TEST_CASE("Money addition is commutative")
{
    Money a(125, 50);
    Money b(89, 75);

    CHECK((a + b).getCents() == (b + a).getCents());
}

// Перевірка бінарного віднімання
TEST_CASE("Money subtraction")
{
    Money a(125, 50);
    Money b(89, 75);

    Money result = a - b;

    CHECK(result.getCents() == 3575);
}

// Перевірка складеного додавання
TEST_CASE("Money compound addition")
{
    Money a(125, 50);
    Money b(89, 75);

    a += b;

    CHECK(a.getCents() == 21525);
}

// Перевірка складеного віднімання
TEST_CASE("Money compound subtraction")
{
    Money a(125, 50);
    Money b(89, 75);

    a -= b;

    CHECK(a.getCents() == 3575);
}

// Перевірка множення Money на ціле число
TEST_CASE("Money multiplication")
{
    Money a(125, 50);

    Money result = a * 3;

    CHECK(result.getCents() == 37650);
}

// Перевірка множення з цілим числом зліва
TEST_CASE("Integer multiplication with Money")
{
    Money a(125, 50);

    Money result = 3 * a;

    CHECK(result.getCents() == 37650);
}

// Перевірка складеного множення
TEST_CASE("Money compound multiplication")
{
    Money a(125, 50);

    a *= 3;

    CHECK(a.getCents() == 37650);
}

// Перевірка унарного мінуса
TEST_CASE("Money unary minus")
{
    Money a(125, 50);

    Money result = -a;

    CHECK(result.getCents() == -12550);
    CHECK(a.getCents() == 12550);
}

// Перевірка рівності Money
TEST_CASE("Money equality")
{
    Money a(100, 50);
    Money b(100, 50);
    Money c(200, 0);

    CHECK(a == b);
    CHECK(a != c);
}

// Перевірка всіх операторів порівняння Money
TEST_CASE("Money comparison operators")
{
    Money a(50, 0);
    Money b(100, 0);

    CHECK(a < b);
    CHECK(b > a);
    CHECK(a <= b);
    CHECK(b >= a);
}

// Перевірка рефлексивності рівності
TEST_CASE("Money equality is reflexive")
{
    Money a(100, 50);

    CHECK(a == a);
}

// Перевірка симетричності рівності
TEST_CASE("Money equality is symmetric")
{
    Money a(100, 50);
    Money b(100, 50);

    CHECK((a == b) == (b == a));
}

// Перевірка рівності Film
TEST_CASE("Film equality")
{
    Film first("Avatar", "James Cameron", 2009, 162);
    Film second("Avatar", "James Cameron", 2009, 180);
    Film third("Titanic", "James Cameron", 1997, 195);

    CHECK(first == second);
    CHECK(first != third);
}

// Перевірка порядку Film
TEST_CASE("Film comparison")
{
    Film first("Avatar", "James Cameron", 2009, 162);
    Film second("Titanic", "James Cameron", 1997, 195);

    CHECK(first < second);
    CHECK(second > first);
    CHECK(first <= second);
    CHECK(second >= first);
}

// Перевірка сортування фільмів
TEST_CASE("Films can be sorted")
{
    std::vector<Film> films;

    films.emplace_back("Titanic", "James Cameron", 1997, 195);
    films.emplace_back("Avatar", "James Cameron", 2009, 162);
    films.emplace_back("Inception", "Christopher Nolan", 2010, 148);
    films.emplace_back("Interstellar", "Christopher Nolan", 2014, 169);
    films.emplace_back("The Matrix", "Lana Wachowski", 1999, 136);

    std::sort(films.begin(), films.end());

    CHECK(std::is_sorted(films.begin(), films.end()));
}

// Перевірка видалення дублікатів у set
TEST_CASE("Film set removes duplicates")
{
    std::set<Film> films;

    films.emplace("Avatar", "James Cameron", 2009, 162);
    films.emplace("Avatar", "James Cameron", 2009, 180);
    films.emplace("Titanic", "James Cameron", 1997, 195);

    CHECK(films.size() == 2);
}
