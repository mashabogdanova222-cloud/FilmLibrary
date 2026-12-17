
#include <doctest/doctest.h>

#include "Library.h"
#include "film.h"
#include "DocumentarySeries.h"

#include <memory>
#include <string>

// Допоміжний клас для перевірки віртуального деструктора
class DestructorTestItem : public LibraryItem
{
public:
    static int destroyed;

    DestructorTestItem()
        : LibraryItem(999, "Destructor test", 2020)
    {
    }

    ~DestructorTestItem() override
    {
        ++destroyed;
    }

    std::string describe() const override
    {
        return "DestructorTestItem";
    }

    int loanDays() const override
    {
        return 7;
    }

    double dailyFine() const override
    {
        return 1.0;
    }

    DestructorTestItem *clone() const override
    {
        return new DestructorTestItem(*this);
    }
};

int DestructorTestItem::destroyed = 0;

// 1. Поліморфний виклик describe()
TEST_CASE("Polymorphic describe")
{
    std::unique_ptr<LibraryItem> film =
        std::make_unique<Film>(
            "Interstellar", "Christopher Nolan", 2014, 169);

    std::unique_ptr<LibraryItem> series =
        std::make_unique<DocumentarySeries>(
            100, "Planet Earth", 2006, 11);

    CHECK(film->describe().find("фільм") != std::string::npos);
    CHECK(series->describe().find("серіал") != std::string::npos);
}

// 2. Різні терміни видачі
TEST_CASE("Different loan periods")
{
    Film film("Interstellar", "Christopher Nolan", 2014, 169);
    DocumentarySeries series(100, "Planet Earth", 2006, 11);

    CHECK(film.loanDays() == 14);
    CHECK(series.loanDays() == 30);
    CHECK(film.loanDays() != series.loanDays());
}

// 3. Сумарний штраф каталогу
TEST_CASE("Total daily fine")
{
    Library library;

    library.addItem(std::make_unique<Film>(
        "Interstellar", "Christopher Nolan", 2014, 169));

    library.addItem(std::make_unique<Film>(
        "Inception", "Christopher Nolan", 2010, 148));

    library.addItem(std::make_unique<DocumentarySeries>(
        100, "Planet Earth", 2006, 11));

    CHECK(library.totalDailyFine() == doctest::Approx(3.75));
}

// 4. Фільтрація каталогу
TEST_CASE("Filter library descriptions")
{
    Library library;

    library.addItem(std::make_unique<Film>(
        "Interstellar", "Christopher Nolan", 2014, 169));

    library.addItem(std::make_unique<Film>(
        "Inception", "Christopher Nolan", 2010, 148));

    library.addItem(std::make_unique<DocumentarySeries>(
        100, "Planet Earth", 2006, 11));

    auto result = library.filterDescriptions(
        [](const LibraryItem &item)
        {
            return item.getReleaseYear() >= 2010;
        });

    CHECK(result.size() == 2);
}

// 5. Клонування зі збереженням динамічного типу
TEST_CASE("Clone preserves dynamic type")
{
    Film film("Interstellar", "Christopher Nolan", 2014, 169);

    std::unique_ptr<LibraryItem> clone(film.clone());

    CHECK(clone->describe() == film.describe());
    CHECK(clone->loanDays() == film.loanDays());

    auto *clonedFilm = dynamic_cast<Film *>(clone.get());

    CHECK(clonedFilm != nullptr);
}

// 6. Віртуальний деструктор
TEST_CASE("Virtual destructor destroys derived object")
{
    DestructorTestItem::destroyed = 0;

    {
        std::unique_ptr<LibraryItem> item =
            std::make_unique<DestructorTestItem>();
    }

    CHECK(DestructorTestItem::destroyed == 1);
}

// 7. Пошук найбільшого терміну видачі
TEST_CASE("Find longest loan")
{
    Library library;

    library.addItem(std::make_unique<Film>(
        "Interstellar", "Christopher Nolan", 2014, 169));

    library.addItem(std::make_unique<DocumentarySeries>(
        100, "Planet Earth", 2006, 11));

    const LibraryItem *result = library.findLongestLoan();

    REQUIRE(result != nullptr);
    CHECK(result->getTitle() == "Planet Earth");
    CHECK(result->loanDays() == 30);
}
