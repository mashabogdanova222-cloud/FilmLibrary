
#include "Money.h"

#include <iomanip>
#include <istream>
#include <ostream>
#include <string>
#include <limits>
#include <cctype>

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

// Виведення грошової суми у форматі 123.45
std::ostream &operator<<(std::ostream &os, const Money &money)
{
    const auto savedFlags = os.flags();
    const auto savedFill = os.fill();

    const long long cents = money.getCents();
    const unsigned long long magnitude =
        cents < 0
            ? static_cast<unsigned long long>(-(cents + 1)) + 1
            : static_cast<unsigned long long>(cents);

    if (cents < 0)
        os << '-';

    os << magnitude / 100
       << '.'
       << std::setw(2) << std::setfill('0') << magnitude % 100;

    os.flags(savedFlags);
    os.fill(savedFill);

    return os;
}

// Введення грошової суми з перевіркою формату
std::istream &operator>>(std::istream &is, Money &money)
{
    std::string input;

    if (!(is >> input))
        return is;

    std::size_t position = 0;
    bool negative = false;

    if (input[position] == '-' || input[position] == '+')
    {
        negative = input[position] == '-';
        ++position;
    }

    if (position == input.size())
    {
        is.setstate(std::ios::failbit);
        return is;
    }

    unsigned long long hryvnias = 0;

    while (position < input.size() &&
           std::isdigit(static_cast<unsigned char>(input[position])))
    {
        const unsigned digit = input[position] - '0';

        if (hryvnias >
            (std::numeric_limits<unsigned long long>::max() - digit) / 10)
        {
            is.setstate(std::ios::failbit);
            return is;
        }

        hryvnias = hryvnias * 10 + digit;
        ++position;
    }

    if (position >= input.size() || input[position] != '.')
    {
        is.setstate(std::ios::failbit);
        return is;
    }

    ++position;

    if (input.size() - position != 2 ||
        !std::isdigit(static_cast<unsigned char>(input[position])) ||
        !std::isdigit(static_cast<unsigned char>(input[position + 1])))
    {
        is.setstate(std::ios::failbit);
        return is;
    }

    const unsigned kopecks =
        (input[position] - '0') * 10 +
        (input[position + 1] - '0');

    const unsigned long long limit =
        negative
            ? static_cast<unsigned long long>(
                  std::numeric_limits<long long>::max()) +
                  1ULL
            : static_cast<unsigned long long>(
                  std::numeric_limits<long long>::max());

    if (hryvnias > (limit - kopecks) / 100)
    {
        is.setstate(std::ios::failbit);
        return is;
    }

    const unsigned long long magnitude = hryvnias * 100 + kopecks;

    long long result;

    if (negative)
    {
        if (magnitude ==
            static_cast<unsigned long long>(
                std::numeric_limits<long long>::max()) +
                1ULL)
        {
            result = std::numeric_limits<long long>::min();
        }
        else
        {
            result = -static_cast<long long>(magnitude);
        }
    }
    else
    {
        result = static_cast<long long>(magnitude);
    }

    money = Money(result / 100, static_cast<int>(result % 100));

    return is;
}
