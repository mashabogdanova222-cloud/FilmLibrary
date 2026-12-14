
#pragma once

#include <string>

class LibraryItem
{
public:
    virtual ~LibraryItem() = default;

    int getInventoryId() const noexcept;
    const std::string &getTitle() const noexcept;
    int getReleaseYear() const noexcept;

    virtual std::string describe() const;
    std::string describe(int width) const;

protected:
    // Конструктор базового класу
    LibraryItem(int inventoryId, std::string title, int releaseYear);

    // Захищені методи для зміни спільних даних
    void setTitleValue(const std::string &title);
    void setReleaseYearValue(int year);

private:
    int inventoryId_;
    std::string title_;
    int releaseYear_;
};
