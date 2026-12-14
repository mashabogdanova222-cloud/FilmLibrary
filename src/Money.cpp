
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

Money &Money::operator+=(const Money &other)
{
    cents_ += other.cents_;
    return *this;
}

Money &Money::operator-=(const Money &other)
{
    cents_ -= other.cents_;
    return *this;
}

Money &Money::operator*=(int multiplier)
{
    cents_ *= multiplier;
    return *this;
}

Money Money::operator-() const
{
    Money result;
    result.cents_ = -cents_;
    return result;
}

Money operator+(Money left, const Money &right)
{
    left += right;
    return left;
}

Money operator-(Money left, const Money &right)
{
    left -= right;
    return left;
}

Money operator*(Money money, int multiplier)
{
    money *= multiplier;
    return money;
}

Money operator*(int multiplier, Money money)
{
    money *= multiplier;
    return money;
}

// Порівняння грошових сум за кількістю копійок
bool operator==(const Money &left, const Money &right)
{
    return left.getCents() == right.getCents();
}

bool operator!=(const Money &left, const Money &right)
{
    return !(left == right);
}

bool operator<(const Money &left, const Money &right)
{
    return left.getCents() < right.getCents();
}

bool operator>(const Money &left, const Money &right)
{
    return right < left;
}

bool operator<=(const Money &left, const Money &right)
{
    return !(right < left);
}

bool operator>=(const Money &left, const Money &right)
{
    return !(left < right);
}
