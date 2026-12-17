
#include "film.h"

#include <iostream>
#include <iomanip>
#include <istream>
#include <ostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <tuple>
#include <string>

namespace
{
    int filmCount = 0;
    int nextInventoryId = 1;
}

// Конструктор за замовчуванням
Film::Film()
    : LibraryItem(nextInventoryId++, "Без назви", 1888),
      director_("Невідомий режисер"),
      initialTitle_("Без назви"),
      actors_(),
      durationMinutes_(1)
{
    ++filmCount;

    std::clog << "Конструктор Film: " << getTitle()
              << ", об'єктів: " << filmCount << '\n';
}

// Конструктор з назвою
Film::Film(std::string title)
    : Film(std::move(title), "Невідомий режисер", 1888, 1)
{
}

// Основний конструктор
Film::Film(std::string title, std::string director,
           int releaseYear, int durationMinutes)
    : LibraryItem(nextInventoryId++, title, releaseYear),
      director_(std::move(director)),
      initialTitle_(title),
      actors_(),
      durationMinutes_(durationMinutes)
{
    if (!checkInvariant())
        throw std::invalid_argument("Некоректні дані фільму");

    ++filmCount;

    std::clog << "Конструктор Film: " << getTitle()
              << ", об'єктів: " << filmCount << '\n';
}

// Конструктор копіювання
Film::Film(const Film &other)
    : LibraryItem(other),
      director_(other.director_),
      initialTitle_(other.initialTitle_),
      actors_(other.actors_),
      durationMinutes_(other.durationMinutes_),
      totalLicenses_(other.totalLicenses_),
      availableLicenses_(other.availableLicenses_)
{
    ++filmCount;

    std::clog << "Копіювання Film: " << getTitle()
              << ", об'єктів: " << filmCount << '\n';
}

// Конструктор переміщення
Film::Film(Film &&other) noexcept
    : LibraryItem(std::move(other)),
      director_(std::move(other.director_)),
      initialTitle_(std::move(other.initialTitle_)),
      actors_(std::move(other.actors_)),
      durationMinutes_(other.durationMinutes_),
      totalLicenses_(other.totalLicenses_),
      availableLicenses_(other.availableLicenses_)
{
    ++filmCount;

    std::clog << "Переміщення Film: " << getTitle()
              << ", об'єктів: " << filmCount << '\n';
}

// Оператор копіювального присвоєння
Film &Film::operator=(const Film &other)
{
    if (this != &other)
    {
        setTitleValue(other.getTitle());
        setReleaseYearValue(other.getReleaseYear());

        director_ = other.director_;
        initialTitle_ = other.initialTitle_;
        actors_ = other.actors_;
        durationMinutes_ = other.durationMinutes_;
        totalLicenses_ = other.totalLicenses_;
        availableLicenses_ = other.availableLicenses_;
    }

    return *this;
}

// Оператор переміщувального присвоєння
Film &Film::operator=(Film &&other)
{
    if (this != &other)
    {
        setTitleValue(other.getTitle());
        setReleaseYearValue(other.getReleaseYear());

        director_ = std::move(other.director_);
        initialTitle_ = std::move(other.initialTitle_);
        actors_ = std::move(other.actors_);
        durationMinutes_ = other.durationMinutes_;
        totalLicenses_ = other.totalLicenses_;
        availableLicenses_ = other.availableLicenses_;
    }

    return *this;
}

// Деструктор
Film::~Film()
{
    --filmCount;

    std::clog << "Деструктор Film: " << getTitle()
              << ", об'єктів: " << filmCount << '\n';
}

// Методи отримання даних
const std::string &Film::getTitle() const
{
    return LibraryItem::getTitle();
}

const std::string &Film::getDirector() const
{
    return director_;
}

int Film::getReleaseYear() const
{
    return LibraryItem::getReleaseYear();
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

// Робота з акторами
void Film::addActor(std::string actor)
{
    actors_.add(std::move(actor));
}

const TagList &Film::getActors() const noexcept
{
    return actors_;
}

// Додаткові методи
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

// Поліморфний опис фільму
std::string Film::describe() const
{
    return "Тип: фільм, ID: " +
           std::to_string(getInventoryId()) +
           ", назва: " + getTitle() +
           ", рік: " + std::to_string(getReleaseYear()) +
           ", режисер: " + director_ +
           ", тривалість: " +
           std::to_string(durationMinutes_) + " хв.";
}

// Термін видачі фільму
int Film::loanDays() const
{
    return 14;
}

// Штраф за кожен день прострочення
double Film::dailyFine() const
{
    return 1.50;
}

// Поліморфне клонування
Film *Film::clone() const
{
    return new Film(*this);
}

// Методи зміни даних
bool Film::setTitle(const std::string &title)
{
    if (!isValidTitle(title))
        return false;

    setTitleValue(title);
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

    setReleaseYearValue(year);
    return checkInvariant();
}

bool Film::setDurationMinutes(int minutes)
{
    if (minutes <= 0)
        return false;

    durationMinutes_ = minutes;
    return checkInvariant();
}

// Операції з ліцензіями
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

// Перевірка коректності даних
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
    return isValidTitle(getTitle()) &&
           !director_.empty() &&
           isValidYear(getReleaseYear()) &&
           durationMinutes_ > 0 &&
           totalLicenses_ >= 0 &&
           availableLicenses_ >= 0 &&
           availableLicenses_ <= totalLicenses_;
}

// Оператори порівняння Film
bool operator==(const Film &left, const Film &right)
{
    return std::make_tuple(
               left.initialTitle_,
               left.director_,
               left.getReleaseYear()) ==
           std::make_tuple(
               right.initialTitle_,
               right.director_,
               right.getReleaseYear());
}

bool operator<(const Film &left, const Film &right)
{
    return std::make_tuple(
               left.initialTitle_,
               left.director_,
               left.getReleaseYear()) <
           std::make_tuple(
               right.initialTitle_,
               right.director_,
               right.getReleaseYear());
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

// Оператор потокового виведення
std::ostream &operator<<(std::ostream &os, const Film &film)
{
    const auto savedFlags = os.flags();

    os << std::quoted(film.getTitle()) << ' '
       << std::quoted(film.getDirector()) << ' '
       << film.getReleaseYear() << ' '
       << film.getDurationMinutes();

    os.flags(savedFlags);

    return os;
}

// Оператор потокового введення
std::istream &operator>>(std::istream &is, Film &film)
{
    std::string title;
    std::string director;
    int year;
    int duration;

    if (!(is >> std::quoted(title) >> std::quoted(director) >> year >> duration))
        return is;

    if (!Film::isValidTitle(title) ||
        director.empty() ||
        !Film::isValidYear(year) ||
        duration <= 0)
    {
        is.setstate(std::ios::failbit);
        return is;
    }

    Film temp(title, director, year, duration);
    film = std::move(temp);

    return is;
}
