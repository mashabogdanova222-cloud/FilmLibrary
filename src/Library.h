
#pragma once

#include "LibraryItem.h"

#include <memory>
#include <vector>

class Library
{
public:
    void addItem(std::unique_ptr<LibraryItem> item);

    const std::vector<std::unique_ptr<LibraryItem>> &getItems() const noexcept;

    std::vector<const LibraryItem *> findByYear(int year) const;

    void printAll() const;

    std::size_t size() const noexcept;

private:
    std::vector<std::unique_ptr<LibraryItem>> items_;
};
