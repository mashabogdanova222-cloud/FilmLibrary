
#include "Loan.h"

#include <doctest/doctest.h>

#include <string>

// Тестовий елемент медіатеки
class LoanTestItem : public LibraryItem
{
public:
    LoanTestItem()
        : LibraryItem(101, "Interstellar", 2014)
    {
    }

    std::string describe() const override
    {
        return "Тестовий фільм";
    }
};

TEST_CASE("Створення запису про видачу")
{
    LoanTestItem film;

    Loan loan("READER-001", film, "2026-12-01");

    CHECK(loan.getReaderId() == "READER-001");
    CHECK(loan.getItem() == &film);
    CHECK(loan.getIssueDate() == "2026-12-01");
    CHECK(loan.getReturnDate().empty());
    CHECK_FALSE(loan.isReturned());
}

TEST_CASE("Запис про видачу з датою повернення")
{
    LoanTestItem film;

    Loan loan(
        "READER-002",
        film,
        "2026-12-01",
        "2026-12-10");

    CHECK(loan.getReaderId() == "READER-002");
    CHECK(loan.getItem() == &film);
    CHECK(loan.getIssueDate() == "2026-12-01");
    CHECK(loan.getReturnDate() == "2026-12-10");
    CHECK(loan.isReturned());
}

TEST_CASE("Loan зберігає посилання на правильний елемент")
{
    LoanTestItem firstFilm;
    LoanTestItem secondFilm;

    Loan loan("READER-003", secondFilm, "2026-12-05");

    CHECK(loan.getItem() != &firstFilm);
    CHECK(loan.getItem() == &secondFilm);
}
