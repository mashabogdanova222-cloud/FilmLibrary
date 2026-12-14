#pragma once
#include <string>

class Film
{
public:
    Film();
    explicit Film(std::string title);
    Film(std::string title, std::string director,
         int releaseYear, int durationMinutes);

    Film(const Film &other);
    Film(Film &&other) noexcept;
    ~Film();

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

private:
    std::string title_;
    std::string director_;
    const std::string initialTitle_;
    int releaseYear_ = 1888;
    int durationMinutes_ = 1;
    int totalLicenses_ = 0;
    int availableLicenses_ = 0;

    bool checkInvariant() const;
};