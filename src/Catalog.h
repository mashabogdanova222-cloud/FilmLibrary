
#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class Catalog
{
private:
    T *data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void grow()
    {
        std::size_t newCapacity = capacity_ == 0 ? 4 : capacity_ * 2;

        T *newData = new T[newCapacity];

        for (std::size_t i = 0; i < size_; ++i)
        {
            newData[i] = std::move(data_[i]);
        }

        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

public:
    Catalog() = default;

    ~Catalog()
    {
        delete[] data_;
    }

    Catalog(const Catalog &other)
        : data_(other.capacity_ ? new T[other.capacity_] : nullptr),
          size_(other.size_),
          capacity_(other.capacity_)
    {
        for (std::size_t i = 0; i < size_; ++i)
        {
            data_[i] = other.data_[i];
        }
    }

    Catalog &operator=(const Catalog &other)
    {
        if (this != &other)
        {
            Catalog temp(other);
            swap(temp);
        }
        return *this;
    }

    Catalog(Catalog &&other) noexcept
        : data_(other.data_),
          size_(other.size_),
          capacity_(other.capacity_)
    {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Catalog &operator=(Catalog &&other) noexcept
    {
        if (this != &other)
        {
            delete[] data_;

            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;

            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    void swap(Catalog &other) noexcept
    {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    void add(const T &item)
    {
        if (size_ == capacity_)
        {
            grow();
        }
        data_[size_++] = item;
    }

    std::size_t size() const
    {
        return size_;
    }

    std::size_t capacity() const
    {
        return capacity_;
    }

    bool empty() const
    {
        return size_ == 0;
    }

    T &at(std::size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range("Catalog index out of range");
        }
        return data_[index];
    }

    const T &at(std::size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range("Catalog index out of range");
        }
        return data_[index];
    }

    using value_type = T;
    using iterator = T *;
    using const_iterator = const T *;

    iterator begin()
    {
        return data_;
    }

    iterator end()
    {
        return data_ + size_;
    }

    const_iterator begin() const
    {
        return data_;
    }

    const_iterator end() const
    {
        return data_ + size_;
    }
};
