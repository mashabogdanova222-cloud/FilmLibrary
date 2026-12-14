
#include "Money.h"

Money::Money(long long hryvnias, int kopecks)
    : cents_(hryvnias * 100 + kopecks)
{
}

long long Money::getCents() const
{
    return cents_;
}

long long Money::getHryvnias() const
{
    return cents_ / 100;
}

int Money::getKopecks() const
{
    return static_cast<int>(cents_ % 100);
}

// Складене додавання
Money &Money::operator+=(const Money &other)
{
    cents_ += other.cents_;
    return *this;
}

// Складене віднімання
Money &Money::operator-=(const Money &other)
{
    cents_ -= other.cents_;
    return *this;
}

// Множення на ціле число
Money &Money::operator*=(int multiplier)
{
    cents_ *= multiplier;
    return *this;
}

// Унарний мінус
Money Money::operator-() const
{
    Money result;
    result.cents_ = -cents_;
    return result;
}

// Бінарне додавання
Money operator+(Money left, const Money &right)
{
    left += right;
    return left;
}

// Бінарне віднімання
Money operator-(Money left, const Money &right)
{
    left -= right;
    return left;
}

// Множення Money на ціле число
Money operator*(Money money, int multiplier)
{
    money *= multiplier;
    return money;
}

// Множення цілого числа на Money
Money operator*(int multiplier, Money money)
{
    money *= multiplier;
    return money;
}
