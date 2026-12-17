
#include "doctest/doctest.h"

#include "LibraryItem.h"
#include "DocumentarySeries.h"
#include "Library.h"
#include "film.h"

#include <memory>
#include <string>

class TestItem final : public LibraryItem
{
public:
    static bool destroyed;

    TestItem()
        : LibraryItem(999, "Тестовий елемент", 2020)
    {
    }

    ~TestItem() override
    {
        destroyed = true;
    }

    std::string describe() const override
    {
        return "Тестовий елемент";
    }

    int loanDays() const override
    {
        return 7;
    }

    double dailyFine() const override
    {
        return 0.5;
    }

    TestItem *clone() const override
    {
        return new TestItem(*this);
    }
};

bool TestItem::destroyed = false;

TEST_CASE("Похідний клас можна передати як базовий")
{
    Film film("Interstellar", "Christopher Nolan", 2014, 169);
    const LibraryItem &item = film;

    CHECK(item.getTitle() == "Interstellar");
    CHECK(item.getReleaseYear() == 2014);
}

TEST_CASE("Гетери базового класу повертають правильні дані")
{
    DocumentarySeries series(10, "Planet Earth", 2006, 11);

    CHECK(series.getInventoryId() == 10);
    CHECK(series.getTitle() == "Planet Earth");
    CHECK(series.getReleaseYear() == 2006);
    CHECK(series.getEpisodeCount() == 11);
}

TEST_CASE("Бібліотека зберігає різні типи елементів")
{
    Library library;

    library.addItem(std::make_unique<Film>(
        "Interstellar", "Christopher Nolan", 2014, 169));

    library.addItem(std::make_unique<DocumentarySeries>(
        20, "Planet Earth", 2006, 11));

    REQUIRE(library.size() == 2);
    CHECK(library.getItems()[0]->getTitle() == "Interstellar");
    CHECK(library.getItems()[1]->getTitle() == "Planet Earth");
}

TEST_CASE("Бібліотека викликає поліморфний метод describe")
{
    Library library;

    library.addItem(std::make_unique<Film>(
        "Inception", "Christopher Nolan", 2010, 148));

    library.addItem(std::make_unique<DocumentarySeries>(
        21, "Blue Planet", 2001, 8));

    CHECK(library.getItems()[0]->describe().find("режисер") !=
          std::string::npos);

    CHECK(library.getItems()[1]->describe().find("епізодів") !=
          std::string::npos);
}

TEST_CASE("Фільтрація за роком працює для різних типів")
{
    Library library;

    library.addItem(std::make_unique<Film>(
        "Interstellar", "Christopher Nolan", 2014, 169));

    library.addItem(std::make_unique<DocumentarySeries>(
        22, "Cosmos", 2014, 13));

    library.addItem(std::make_unique<DocumentarySeries>(
        23, "Planet Earth", 2006, 11));

    const auto result = library.findByYear(2014);

    REQUIRE(result.size() == 2);
    CHECK(result[0]->getTitle() == "Interstellar");
    CHECK(result[1]->getTitle() == "Cosmos");
}

TEST_CASE("Деструктор похідного класу викликається через базовий вказівник")
{
    TestItem::destroyed = false;

    {
        std::unique_ptr<LibraryItem> item =
            std::make_unique<TestItem>();
    }

    CHECK(TestItem::destroyed);
}

TEST_CASE("using повертає перевантаження describe")
{
    Film film("Inception", "Christopher Nolan", 2010, 148);

    CHECK(!film.describe().empty());
    CHECK(!film.describe(60).empty());
}

TEST_CASE("Видалення бібліотеки звільняє всі елементи")
{
    TestItem::destroyed = false;

    {
        Library library;
        library.addItem(std::make_unique<TestItem>());

        CHECK(library.size() == 1);
        CHECK_FALSE(TestItem::destroyed);
    }

    CHECK(TestItem::destroyed);
}
