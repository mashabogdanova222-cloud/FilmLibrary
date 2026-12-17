
#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <utility>
#include <memory>

#include "film.h"
#include "Money.h"
#include "Library.h"
#include "DocumentarySeries.h"

void printMoney(const char *label, const Money &money)
{
    std::cout << label
              << money.getHryvnias() << " UAH "
              << money.getKopecks() << " kop.\n";
}

int main()
{
    // Демонстрація класу Film
    std::vector<Film> films;

    films.emplace_back("Interstellar", "Christopher Nolan", 2014, 169);
    films.emplace_back("Inception", "Christopher Nolan", 2010, 148);
    films.emplace_back("Titanic", "James Cameron", 1997, 195);
    films.emplace_back("Avatar", "James Cameron", 2009, 162);

    for (auto &film : films)
    {
        film.addLicenses(10);
        film.lendLicense();
        film.lendLicense();

        std::cout << "Film: " << film.getTitle() << '\n';
        std::cout << "Director: " << film.getDirector() << '\n';
        std::cout << "Release year: " << film.getReleaseYear() << '\n';
        std::cout << "Duration: " << film.getDurationMinutes()
                  << " minutes\n";
        std::cout << "Duration in hours: "
                  << film.getDurationHours() << '\n';
        std::cout << "Total licenses: "
                  << film.getTotalLicenses() << '\n';
        std::cout << "Available licenses: "
                  << film.getAvailableLicenses() << '\n';
        std::cout << "Lent out: " << film.getLentOut() << '\n';
        std::cout << "Available: "
                  << (film.isAvailable() ? "Yes" : "No") << '\n';

        std::cout << "------------------------\n";
    }

    // Збереження каталогу у файл
    {
        std::ofstream outFile("catalog.txt");

        if (!outFile)
        {
            std::cerr << "Помилка відкриття файлу для запису\n";
            return 1;
        }

        for (const auto &film : films)
        {
            outFile << film << '\n';
        }

        if (!outFile)
        {
            std::cerr << "Помилка збереження каталогу\n";
            return 1;
        }
    }

    std::cout << "\nКаталог збережено у catalog.txt\n";

    // Завантаження каталогу з файлу
    std::vector<Film> restoredFilms;

    {
        std::ifstream inFile("catalog.txt");

        if (!inFile)
        {
            std::cerr << "Помилка відкриття файлу для читання\n";
            return 1;
        }

        Film film;

        while (inFile >> film)
        {
            restoredFilms.push_back(std::move(film));
        }

        if (!inFile.eof())
        {
            std::cerr << "Помилка читання каталогу\n";
            return 1;
        }
    }

    // Перевірка відновленого каталогу
    bool catalogsEqual =
        films.size() == restoredFilms.size() &&
        std::equal(
            films.begin(),
            films.end(),
            restoredFilms.begin());

    if (catalogsEqual)
    {
        std::cout << "Каталог відновлено без втрат\n";
    }
    else
    {
        std::cout << "Помилка: каталоги відрізняються\n";
    }

    // Демонстрація поліморфізму: лабораторна робота 7
    std::cout << "\n===== LAB 7: POLYMORPHISM =====\n";

    Library library;

    library.addItem(std::make_unique<Film>(
        "Interstellar", "Christopher Nolan", 2014, 169));

    library.addItem(std::make_unique<Film>(
        "Inception", "Christopher Nolan", 2010, 148));

    library.addItem(std::make_unique<DocumentarySeries>(
        100, "Planet Earth", 2006, 11));

    // Поліморфний друк каталогу
    std::cout << "\nLibrary catalog:\n";
    library.printAll();

    // Термін видачі та штраф кожного елемента
    std::cout << "\nLoan periods and daily fines:\n";

    for (const auto &item : library.getItems())
    {
        std::cout << item->getTitle()
                  << " | Loan days: " << item->loanDays()
                  << " | Daily fine: " << item->dailyFine()
                  << '\n';
    }

    // Сумарний штраф за день
    std::cout << "\nTotal daily fine: "
              << library.totalDailyFine() << '\n';

    // Пошук найбільшого терміну видачі
    const LibraryItem *longestLoan = library.findLongestLoan();

    if (longestLoan != nullptr)
    {
        std::cout << "Longest loan item: "
                  << longestLoan->getTitle()
                  << " | Days: " << longestLoan->loanDays()
                  << '\n';
    }

    // Фільтрація за роком випуску
    std::cout << "\nItems released since 2010:\n";

    auto filteredItems = library.filterDescriptions(
        [](const LibraryItem &item)
        {
            return item.getReleaseYear() >= 2010;
        });

    for (const auto &description : filteredItems)
    {
        std::cout << description << '\n';
    }

    // Поліморфне клонування
    std::cout << "\nCloning first library item:\n";

    if (!library.getItems().empty())
    {
        std::unique_ptr<LibraryItem> clonedItem(
            library.getItems().front()->clone());

        std::cout << clonedItem->describe() << '\n';
        std::cout << "Cloned loan days: "
                  << clonedItem->loanDays() << '\n';
    }

    // Демонстрація арифметичних операторів Money
    Money firstAmount(125, 50);
    Money secondAmount(89, 75);

    std::cout << "\nMoney arithmetic demonstration:\n";

    printMoney("First amount: ", firstAmount);
    printMoney("Second amount: ", secondAmount);

    printMoney("a + b = ", firstAmount + secondAmount);
    printMoney("a - b = ", firstAmount - secondAmount);
    printMoney("a * 3 = ", firstAmount * 3);
    printMoney("3 * a = ", 3 * firstAmount);
    printMoney("-a = ", -firstAmount);

    Money sum = firstAmount;
    sum += secondAmount;
    printMoney("a += b: ", sum);

    Money difference = firstAmount;
    difference -= secondAmount;
    printMoney("a -= b: ", difference);

    Money product = firstAmount;
    product *= 3;
    printMoney("a *= 3: ", product);

    return 0;
}
