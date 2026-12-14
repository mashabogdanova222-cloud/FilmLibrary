
#include "Library.h"

#include <iostream>
#include <stdexcept>

void Library::addItem(std::unique_ptr<LibraryItem> item)
{
    if (!item)
    {
        throw std::invalid_argument("Неможливо додати порожній елемент");
    }

    items_.push_back(std::move(item));
}

const std::vector<std::unique_ptr<LibraryItem>> &
Library::getItems() const noexcept
{
    return items_;
}

std::vector<const LibraryItem *> Library::findByYear(int year) const
{
    std::vector<const LibraryItem *> result;

    for (const auto &item : items_)
    {
        if (item->getReleaseYear() == year)
        {
            result.push_back(item.get());
        }
    }

    return result;
}

void Library::printAll() const
{
    for (const auto &item : items_)
    {
        std::cout << item->describe() << '\n';
    }
}

std::size_t Library::size() const noexcept
{
    return items_.size();
}
