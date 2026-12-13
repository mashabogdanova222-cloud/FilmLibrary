#include <iostream>
#include <vector>
#include "film.h"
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

    return 0;
}