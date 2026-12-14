
#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class TagListV2
{
public:
    void add(std::string actor)
    {
        items_.push_back(std::move(actor));
    }

    const std::string &at(std::size_t index) const
    {
        if (index >= items_.size())
        {
            throw std::out_of_range(
                "Індекс актора поза межами масиву");
        }

        return items_[index];
    }

    std::size_t size() const noexcept
    {
        return items_.size();
    }

private:
    // std::vector самостійно керує динамічною пам'яттю.
    std::vector<std::string> items_;
};
