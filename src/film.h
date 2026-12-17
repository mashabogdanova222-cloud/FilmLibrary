
#pragma once

#include <string>
#include <iosfwd>
#include "tag_list.h"
#include "LibraryItem.h"

class Film : public LibraryItem
{
public:
    Film();
    explicit Film(std::string title);
    Film(std::string title, std::string director,
         int releaseYear, int durationMinutes);

    Film(const Film &other);
    Film(Film &&other) noexcept;
    ~Film() override;

    Film &operator=(const Film &other);
    Film &operator=(Film &&other);

    const std::string &getTitle() const;
    const std::string &getDirector() const;
    int getReleaseYear() const;
    int getDurationMinutes() const;
    int getTotalLicenses() const;
    int getAvailableLicenses() const;

    double getDurationHours() const;
    int getLentOut() const;
    bool isAvailable() const;
    bool isValid() const;

    bool setTitle(const std::string &title);
    bool setDirector(const std::string &director);
    bool setReleaseYear(int year);
    bool setDurationMinutes(int minutes);
    bool lendLicense();
    bool returnLicense();
    bool addLicenses(int count);

    static bool isValidYear(int year);
    static bool isValidTitle(const std::string &title);
    void addActor(std::string actor);
    const TagList &getActors() const noexcept;

    using LibraryItem::describe;
    std::string describe() const override;

    // Поліморфний інтерфейс лабораторної роботи 7
    int loanDays() const override;
    double dailyFine() const override;
    Film *clone() const override;

    friend bool operator==(const Film &left, const Film &right);
    friend bool operator<(const Film &left, const Film &right);

private:
    std::string director_;
    std::string initialTitle_;
    TagList actors_;
    int durationMinutes_ = 1;
    int totalLicenses_ = 0;
    int availableLicenses_ = 0;

    bool checkInvariant() const;
};

bool operator!=(const Film &left, const Film &right);
bool operator>(const Film &left, const Film &right);
bool operator<=(const Film &left, const Film &right);
bool operator>=(const Film &left, const Film &right);

std::ostream &operator<<(std::ostream &os, const Film &film);
std::istream &operator>>(std::istream &is, Film &film);
