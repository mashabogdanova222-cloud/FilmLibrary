#include "film.h"
#include <utility>
#include <limits>

// Конструктор класу
Film::Film(std::string title, std::string director,
           int releaseYear, int durationMinutes)
    : title_(std::move(title)),
      director_(std::move(director)),
      releaseYear_(releaseYear),
      durationMinutes_(durationMinutes)
{
}

// Методи отримання даних
const std::string &Film::getTitle() const
{
    return title_;
}

const std::string &Film::getDirector() const
{
    return director_;
}

int Film::getReleaseYear() const
{
    return releaseYear_;
}

int Film::getDurationMinutes() const
{
    return durationMinutes_;
}

int Film::getTotalLicenses() const
{
    return totalLicenses_;
}

int Film::getAvailableLicenses() const
{
    return availableLicenses_;
}

// Обчислювальні методи
double Film::getDurationHours() const
{
    return static_cast<double>(durationMinutes_) / 60.0;
}

int Film::getLentOut() const
{
    return totalLicenses_ - availableLicenses_;
}

bool Film::isAvailable() const
{
    return availableLicenses_ > 0;
}

// Методи зміни стану
bool Film::setTitle(const std::string &title)
{
    if (!isValidTitle(title))
        return false;

    title_ = title;
    return checkInvariant();
}

bool Film::setDirector(const std::string &director)
{
    if (director.empty())
        return false;

    director_ = director;
    return checkInvariant();
}

bool Film::setReleaseYear(int year)
{
    if (!isValidYear(year))
        return false;

    releaseYear_ = year;
    return checkInvariant();
}

bool Film::setDurationMinutes(int minutes)
{
    if (minutes <= 0)
        return false;

    durationMinutes_ = minutes;
    return checkInvariant();
}

bool Film::lendLicense()
{
    if (availableLicenses_ <= 0)
        return false;

    --availableLicenses_;
    return checkInvariant();
}

bool Film::returnLicense()
{
    if (availableLicenses_ >= totalLicenses_)
        return false;

    ++availableLicenses_;
    return checkInvariant();
}

bool Film::addLicenses(int count)
{
    if (count <= 0 ||
        count > std::numeric_limits<int>::max() - totalLicenses_)
        return false;

    totalLicenses_ += count;
    availableLicenses_ += count;

    return checkInvariant();
}

// Статичний метод перевірки року
bool Film::isValidYear(int year)
{
    return year >= 1888 && year <= 2026;
}

// Статичний метод перевірки формату назви
bool Film::isValidTitle(const std::string &title)
{
    return !title.empty() &&
           title.find_first_not_of(" \t\n\r") != std::string::npos;
}

// Перевірка інваріанта класу
bool Film::checkInvariant() const
{
    return isValidTitle(title_) &&
           !director_.empty() &&
           isValidYear(releaseYear_) &&
           durationMinutes_ > 0 &&
           totalLicenses_ >= 0 &&
           availableLicenses_ >= 0 &&
           availableLicenses_ <= totalLicenses_;
}