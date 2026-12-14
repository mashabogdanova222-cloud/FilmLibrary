#include "src/film.h"
#include "src/viewer.h"
#include <iostream>
#include <memory>
#include <vector>

Film globalFilm("Глобальний фільм", "Режисер", 2020, 120);

void demonstrateStaticObject()
{
    static Viewer staticViewer("Статичний глядач", 1, true);
}

int main()
{
    std::clog << "\n--- Початок main ---\n";

    Film automaticFilm("Автоматичний фільм", "Режисер", 2021, 100);
    Viewer automaticViewer("Автоматичний глядач", 2, true);

    {
        Film localFilm("Локальний фільм", "Режисер", 2022, 110);
        Viewer localViewer("Локальний глядач", 3, true);
    }

    demonstrateStaticObject();

    // Раніше тут використовувався raw new:
    // Film* leakedFilm = new Film("Витік пам'яті", "Режисер", 2023, 90);
    // Об'єкт не видалявся, що спричиняло витік пам'яті.

    auto ownedFilm = std::make_unique<Film>(
        "Керований фільм", "Режисер", 2024, 130);

    std::vector<Film> films;
    films.reserve(2);
    films.emplace_back("Перший фільм", "Режисер", 2019, 100);
    films.emplace_back("Другий фільм", "Режисер", 2020, 105);

    std::clog << "\n--- Завершення main ---\n";
    return 0;
}