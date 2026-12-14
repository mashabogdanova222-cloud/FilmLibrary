
#pragma once

#include <cstddef>
#include <string>

class TagList
{
public:
    TagList() noexcept = default;

    // Деструктор звільняє динамічний масив.
    ~TagList();

    // Конструктор копіювання створює незалежну копію масиву.
    TagList(const TagList &other);

    // Копіювальне присвоєння використовує copy-and-swap.
    TagList &operator=(const TagList &other);

    // Конструктор переміщення передає володіння масивом.
    TagList(TagList &&other) noexcept;

    // Переміщувальне присвоєння передає володіння ресурсом.
    TagList &operator=(TagList &&other) noexcept;

    void add(std::string actor);
    const std::string &at(std::size_t index) const;
    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;

    static std::size_t copyCount() noexcept;
    static std::size_t moveCount() noexcept;
    static void resetCounters() noexcept;

    friend void swap(TagList &first, TagList &second) noexcept;

private:
    std::string *items_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    static std::size_t copies_;
    static std::size_t moves_;
};
