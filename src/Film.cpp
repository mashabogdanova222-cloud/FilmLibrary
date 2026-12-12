
#include "Film.h"
#include <utility>

// Конструктор класу
Film::Film(std::string title, std::string director,
           int releaseYear, int durationMinutes)
    : title_(std::move(title)),
      director_(std::move(director)),
      releaseYear_(releaseYear),
      durationMinutes_(durationMinutes)
{
}

// Метод отримання назви фільму
std::string Film::getTitle() const
{
    return title_;
}

// Метод отримання режисера
std::string Film::getDirector() const
{
    return director_;
}

// Метод отримання року випуску
int Film::getReleaseYear() const
{
    return releaseYear_;
}

// Метод отримання тривалості у хвилинах
int Film::getDurationMinutes() const
{
    return durationMinutes_;
}

// Метод обчислення тривалості у годинах
double Film::getDurationHours() const
{
    return durationMinutes_ / 60.0;
}
