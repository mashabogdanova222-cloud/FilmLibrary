
#include <doctest/doctest.h>
#include "Money.h"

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
