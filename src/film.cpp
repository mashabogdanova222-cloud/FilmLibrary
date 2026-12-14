
#include "film.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <tuple>

namespace
{
    int filmCount = 0;
}

Film::Film()
    : title_("Без назви"),
      director_("Невідомий режисер"),
      initialTitle_(title_),
      actors_(),
      releaseYear_(1888),
      durationMinutes_(1)
{
    ++filmCount;
    std::clog << "Конструктор Film: " << title_
              << ", об'єктів: " << filmCount << '\n';
}

Film::Film(std::string title)
    : Film(std::move(title), "Невідомий режисер", 1888, 1)
{
}

Film::Film(std::string title, std::string director,
           int releaseYear, int durationMinutes)
    : title_(std::move(title)),
      director_(std::move(director)),
      initialTitle_(title_),
      actors_(),
      releaseYear_(releaseYear),
      durationMinutes_(durationMinutes)
{
    if (!checkInvariant())
    {
        throw std::invalid_argument("Некоректні дані фільму");
    }

    ++filmCount;
    std::clog << "Конструктор Film: " << title_
              << ", об'єктів: " << filmCount << '\n';
}

Film::Film(const Film &other)
    : title_(other.title_),
      director_(other.director_),
      initialTitle_(other.initialTitle_),
      actors_(other.actors_),
      releaseYear_(other.releaseYear_),
      durationMinutes_(other.durationMinutes_),
      totalLicenses_(other.totalLicenses_),
      availableLicenses_(other.availableLicenses_)
{
    ++filmCount;
    std::clog << "Копіювання Film: " << title_
              << ", об'єктів: " << filmCount << '\n';
}

Film::Film(Film &&other) noexcept
    : title_(std::move(other.title_)),
      director_(std::move(other.director_)),
      initialTitle_(other.initialTitle_),
      actors_(std::move(other.actors_)),
      releaseYear_(other.releaseYear_),
      durationMinutes_(other.durationMinutes_),
      totalLicenses_(other.totalLicenses_),
      availableLicenses_(other.availableLicenses_)
{
    ++filmCount;
    std::clog << "Переміщення Film: " << title_
              << ", об'єктів: " << filmCount << '\n';
}

Film::~Film()
{
    --filmCount;
    std::clog << "Деструктор Film: " << title_
              << ", об'єктів: " << filmCount << '\n';
}

const std::string &Film::getTitle() const { return title_; }
const std::string &Film::getDirector() const { return director_; }
int Film::getReleaseYear() const { return releaseYear_; }
int Film::getDurationMinutes() const { return durationMinutes_; }
int Film::getTotalLicenses() const { return totalLicenses_; }
int Film::getAvailableLicenses() const { return availableLicenses_; }

void Film::addActor(std::string actor)
{
    actors_.add(std::move(actor));
}

const TagList &Film::getActors() const noexcept
{
    return actors_;
}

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

bool Film::isValid() const
{
    return checkInvariant();
}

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
        count >= std::numeric_limits<int>::max() - totalLicenses_)
    {
        return false;
    }

    totalLicenses_ += count;
    availableLicenses_ += count;
    return checkInvariant();
}

bool Film::isValidYear(int year)
{
    return year >= 1888 && year <= 2026;
}

bool Film::isValidTitle(const std::string &title)
{
    return !title.empty() &&
           title.find_first_not_of(" \t\n\r") != std::string::npos;
}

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

// Рівність фільмів за незмінними ідентифікаційними даними
bool operator==(const Film &left, const Film &right)
{
    return std::tie(left.initialTitle_, left.director_, left.releaseYear_) ==
           std::tie(right.initialTitle_, right.director_, right.releaseYear_);
}

// Лексикографічне порівняння фільмів
bool operator<(const Film &left, const Film &right)
{
    return std::tie(left.initialTitle_, left.director_, left.releaseYear_) <
           std::tie(right.initialTitle_, right.director_, right.releaseYear_);
}

bool operator!=(const Film &left, const Film &right)
{
    return !(left == right);
}

bool operator>(const Film &left, const Film &right)
{
    return right < left;
}

bool operator<=(const Film &left, const Film &right)
{
    return !(right < left);
}

bool operator>=(const Film &left, const Film &right)
{
    return !(left < right);
}
