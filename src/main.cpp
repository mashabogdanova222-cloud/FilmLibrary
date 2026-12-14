
#include <iostream>
#include <vector>

#include "film.h"
#include "Money.h"

void printMoney(const char *label, const Money &money)
{
    std::cout << label
              << money.getHryvnias() << " UAH "
              << money.getKopecks() << " kop.\n";
}

int main()
{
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

    // Демонстрація арифметичних операторів Money
    Money firstAmount(125, 50);
    Money secondAmount(89, 75);

    std::cout << "\nMoney arithmetic demonstration:\n";

    printMoney("First amount: ", firstAmount);
    printMoney("Second amount: ", secondAmount);

    // Бінарне додавання
    printMoney("a + b = ", firstAmount + secondAmount);

    // Бінарне віднімання
    printMoney("a - b = ", firstAmount - secondAmount);

    // Множення з множником справа
    printMoney("a * 3 = ", firstAmount * 3);

    // Множення з множником зліва
    printMoney("3 * a = ", 3 * firstAmount);

    // Унарний мінус
    printMoney("-a = ", -firstAmount);

    // Складене додавання
    Money sum = firstAmount;
    sum += secondAmount;
    printMoney("a += b: ", sum);

    // Складене віднімання
    Money difference = firstAmount;
    difference -= secondAmount;
    printMoney("a -= b: ", difference);

    // Складене множення
    Money product = firstAmount;
    product *= 3;
    printMoney("a *= 3: ", product);

    return 0;
}
