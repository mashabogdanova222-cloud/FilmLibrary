
#pragma once

#include <string>

class LibraryItem
{
public:
    virtual ~LibraryItem() = default;
    int getInventoryId() const noexcept;
    const std::string &getTitle() const noexcept;
    int getReleaseYear() const noexcept;

    // Абстрактний поліморфний інтерфейс
    virtual std::string describe() const = 0;
    virtual int loanDays() const = 0;
    virtual double dailyFine() const = 0;
    virtual LibraryItem *clone() const = 0;

    std::string describe(int width) const;

protected:
    LibraryItem(int inventoryId, std::string title, int releaseYear);

    void setTitleValue(const std::string &title);
    void setReleaseYearValue(int year);

private:
    int inventoryId_;
    std::string title_;
    int releaseYear_;
};
