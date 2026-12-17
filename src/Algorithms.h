
#pragma once

#include "Catalog.h"

#include <iostream>
#include <type_traits>
#include <utility>
#include <string>

// Виведення значення будь-якого типу
template <typename T>
void printValue(const T &value)
{
    std::cout << value;
}

// Спеціалізація для bool
template <>
inline void printValue<bool>(const bool &value)
{
    std::cout << (value ? "так" : "ні");
}

// Пошук першого елемента за предикатом
template <typename Container, typename Predicate>
auto findIf(Container &container, Predicate predicate)
{
    for (auto it = container.begin(); it != container.end(); ++it)
    {
        if (predicate(*it))
        {
            return it;
        }
    }

    return container.end();
}

// Підрахунок елементів за предикатом
template <typename Container, typename Predicate>
std::size_t countIf(const Container &container, Predicate predicate)
{
    std::size_t count = 0;

    for (const auto &item : container)
    {
        if (predicate(item))
        {
            ++count;
        }
    }

    return count;
}

// Виведення всіх елементів контейнера
template <typename Container>
void printAll(const Container &container)
{
    for (const auto &item : container)
    {
        printValue(item);

        if constexpr (std::is_arithmetic_v<typename Container::value_type>)
        {
            std::cout << ", ";
        }
        else
        {
            std::cout << '\n';
        }
    }

    if constexpr (std::is_arithmetic_v<typename Container::value_type>)
    {
        std::cout << '\n';
    }
}

// Перетворення елементів у новий Catalog
template <typename Container, typename Function>
auto transformTo(const Container &container, Function function)
{
    using ResultType = decltype(function(*container.begin()));

    Catalog<ResultType> result;

    for (const auto &item : container)
    {
        result.add(function(item));
    }

    return result;
}

// Зведення контейнера до одного значення
template <typename Container, typename Value, typename Function>
Value reduce(const Container &container, Value initial, Function function)
{
    for (const auto &item : container)
    {
        initial = function(initial, item);
    }

    return initial;
}
