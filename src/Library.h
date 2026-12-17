
#pragma once

#include "LibraryItem.h"

#include <memory>
#include <vector>
#include <string>
#include <functional>

class Library
{
public:
    void addItem(std::unique_ptr<LibraryItem> item);

    const std::vector<std::unique_ptr<LibraryItem>> &
    getItems() const noexcept;

    std::vector<const LibraryItem *> findByYear(int year) const;

    void printAll() const;

    std::size_t size() const noexcept;

    // Лабораторна робота 7

    // Сумарний штраф за один день прострочення
    double totalDailyFine() const;

    // Пошук елемента з найбільшим терміном видачі
    const LibraryItem *findLongestLoan() const;

    // Фільтрація каталогу за умовою
    std::vector<std::string> filterDescriptions(
        const std::function<bool(const LibraryItem &)> &predicate) const;

private:
    std::vector<std::unique_ptr<LibraryItem>> items_;
};
