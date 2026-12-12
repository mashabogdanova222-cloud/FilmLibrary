
#include <iostream>
#include <vector>
#include "Film.h"

int main()
{
    // Створення колекції фільмів
    std::vector<Film> films;

    films.push_back(Film("Interstellar", "Christopher Nolan", 2014, 169));
    films.push_back(Film("Inception", "Christopher Nolan", 2010, 148));
    films.push_back(Film("Titanic", "James Cameron", 1997, 195));
    films.push_back(Film("Avatar", "James Cameron", 2009, 162));

    // Виведення інформації про кожен фільм
    for (const auto &film : films)
    {
        std::cout << "Film: " << film.getTitle() << std::endl;
        std::cout << "Director: " << film.getDirector() << std::endl;
        std::cout << "Release year: " << film.getReleaseYear() << std::endl;
        std::cout << "Duration: " << film.getDurationMinutes() << " minutes" << std::endl;
        std::cout << "Duration in hours: " << film.getDurationHours() << std::endl;

        std::cout << "------------------------" << std::endl;
    }

    return 0;
}
