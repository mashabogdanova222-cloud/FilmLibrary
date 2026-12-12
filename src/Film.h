
#pragma once

#include <string>

class Film
{
private:
    std::string title_;
    std::string director_;
    int releaseYear_;
    int durationMinutes_;

public:
    Film(std::string title, std::string director,
         int releaseYear, int durationMinutes);

    std::string getTitle() const;
    std::string getDirector() const;
    int getReleaseYear() const;
    int getDurationMinutes() const;

    double getDurationHours() const;
};
