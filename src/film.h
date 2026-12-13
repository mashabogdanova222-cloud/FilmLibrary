#pragma once

#include <string>

// Інваріант класу Film:
// 1. Назва фільму не порожня.
// 2. Ім'я режисера не порожнє.
// 3. Рік випуску знаходиться в діапазоні [1888, 2026].
// 4. Тривалість фільму більша за нуль.
// 5. Загальна кількість ліцензій не від'ємна.
// 6. Кількість доступних ліцензій знаходиться
//    в діапазоні [0, totalLicenses_].

class Film
{

public:
    Film(std::string title, std::string director,
         int releaseYear, int durationMinutes);

    // Методи отримання даних
    const std::string &getTitle() const;
    const std::string &getDirector() const;
    int getReleaseYear() const;
    int getDurationMinutes() const;
    int getTotalLicenses() const;
    int getAvailableLicenses() const;

    // Обчислювальні методи
    double getDurationHours() const;
    int getLentOut() const;
    bool isAvailable() const;

    // Методи зміни стану
    bool setTitle(const std::string &title);
    bool setDirector(const std::string &director);
    bool setReleaseYear(int year);
    bool setDurationMinutes(int minutes);
    bool lendLicense();
    bool returnLicense();
    bool addLicenses(int count);

    // Статичні методи перевірки
    static bool isValidYear(int year);
    static bool isValidTitle(const std::string &title);

private:
    std::string title_;
    std::string director_;
    int releaseYear_ = 1888;
    int durationMinutes_ = 1;
    int totalLicenses_ = 0;
    int availableLicenses_ = 0;

    bool checkInvariant() const;
};