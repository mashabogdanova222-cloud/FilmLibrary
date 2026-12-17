
#include "Library.h"

#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <utility>

void Library::addItem(std::unique_ptr<LibraryItem> item)
{
    if (!item)
    {
        throw std::invalid_argument(
            "Неможливо додати порожній елемент");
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

// Сумарний штраф за один день прострочення
double Library::totalDailyFine() const
{
    double total = 0.0;

    for (const auto &item : items_)
    {
        total += item->dailyFine();
    }

    return total;
}

// Пошук елемента з найбільшим терміном видачі
const LibraryItem *Library::findLongestLoan() const
{
    if (items_.empty())
    {
        return nullptr;
    }

    const LibraryItem *result = items_.front().get();

    for (const auto &item : items_)
    {
        if (item->loanDays() > result->loanDays())
        {
            result = item.get();
        }
    }

    return result;
}

// Фільтрація каталогу за умовою
std::vector<std::string> Library::filterDescriptions(
    const std::function<bool(const LibraryItem &)> &predicate) const
{
    std::vector<std::string> result;

    for (const auto &item : items_)
    {
        if (predicate(*item))
        {
            result.push_back(item->describe());
        }
    }

    return result;
}
