
#include "LibraryItem.h"

#include <sstream>
#include <iomanip>
#include <utility>
#include <iostream>

LibraryItem::LibraryItem(int inventoryId, std::string title, int releaseYear)
    : inventoryId_(inventoryId),
      title_(std::move(title)),
      releaseYear_(releaseYear)
{
    std::clog << "Конструктор LibraryItem: " << title_ << '\n';
}

int LibraryItem::getInventoryId() const noexcept
{
    return inventoryId_;
}

const std::string &LibraryItem::getTitle() const noexcept
{
    return title_;
}

int LibraryItem::getReleaseYear() const noexcept
{
    return releaseYear_;
}

LibraryItem::~LibraryItem()
{
    std::clog << "Деструктор LibraryItem: " << title_ << '\n';
}

void LibraryItem::setTitleValue(const std::string &title)
{
    title_ = title;
}

void LibraryItem::setReleaseYearValue(int year)
{
    releaseYear_ = year;
}

std::string LibraryItem::describe() const
{
    std::ostringstream result;

    result << "ID: " << inventoryId_
           << ", назва: " << title_
           << ", рік: " << releaseYear_;

    return result.str();
}

std::string LibraryItem::describe(int width) const
{
    std::ostringstream result;
    result << std::left << std::setw(width) << describe();

    return result.str();
}
