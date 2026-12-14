
#pragma once

class Money
{
public:
    Money(long long hryvnias = 0, int kopecks = 0);

    long long getCents() const;
    long long getHryvnias() const;
    int getKopecks() const;

    Money &operator+=(const Money &other);
    Money &operator-=(const Money &other);
    Money &operator*=(int multiplier);

    Money operator-() const;

private:
    long long cents_ = 0;
};

Money operator+(Money left, const Money &right);
Money operator-(Money left, const Money &right);
Money operator*(Money money, int multiplier);
Money operator*(int multiplier, Money money);

bool operator==(const Money &left, const Money &right);
bool operator!=(const Money &left, const Money &right);
bool operator<(const Money &left, const Money &right);
bool operator>(const Money &left, const Money &right);
bool operator<=(const Money &left, const Money &right);
bool operator>=(const Money &left, const Money &right);
