
#include "tag_list.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

std::size_t TagList::copies_ = 0;
std::size_t TagList::moves_ = 0;

TagList::~TagList()
{
    delete[] items_;
}

TagList::TagList(const TagList &other)
    : items_(other.capacity_ ? new std::string[other.capacity_] : nullptr),
      size_(other.size_),
      capacity_(other.capacity_)
{
    try
    {
        for (std::size_t i = 0; i < size_; ++i)
        {
            items_[i] = other.items_[i];
        }
    }
    catch (...)
    {
        delete[] items_;
        throw;
    }

    ++copies_;
}

TagList &TagList::operator=(const TagList &other)
{
    if (this != &other)
    {
        TagList temp(other);
        swap(*this, temp);
    }

    return *this;
}

TagList::TagList(TagList &&other) noexcept
    : items_(other.items_),
      size_(other.size_),
      capacity_(other.capacity_)
{
    other.items_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    ++moves_;
}

TagList &TagList::operator=(TagList &&other) noexcept
{
    if (this != &other)
    {
        delete[] items_;

        items_ = other.items_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.items_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;

        ++moves_;
    }

    return *this;
}

void TagList::add(std::string actor)
{
    if (size_ == capacity_)
    {
        const std::size_t newCapacity =
            capacity_ == 0 ? 2 : capacity_ * 2;

        std::string *newItems = new std::string[newCapacity];

        try
        {
            for (std::size_t i = 0; i < size_; ++i)
            {
                newItems[i] = std::move(items_[i]);
            }
        }
        catch (...)
        {
            delete[] newItems;
            throw;
        }

        delete[] items_;
        items_ = newItems;
        capacity_ = newCapacity;
    }

    items_[size_] = std::move(actor);
    ++size_;
}

const std::string &TagList::at(std::size_t index) const
{
    if (index >= size_)
    {
        throw std::out_of_range("Індекс актора поза межами масиву");
    }

    return items_[index];
}

std::size_t TagList::size() const noexcept
{
    return size_;
}

std::size_t TagList::capacity() const noexcept
{
    return capacity_;
}

std::size_t TagList::copyCount() noexcept
{
    return copies_;
}

std::size_t TagList::moveCount() noexcept
{
    return moves_;
}

void TagList::resetCounters() noexcept
{
    copies_ = 0;
    moves_ = 0;
}

void swap(TagList &first, TagList &second) noexcept
{
    using std::swap;

    swap(first.items_, second.items_);
    swap(first.size_, second.size_);
    swap(first.capacity_, second.capacity_);
}
