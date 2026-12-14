
#pragma once

class Money
{
public:
    Money(long long hryvnias = 0, int kopecks = 0);

    long long getCents() const;
    long long getHryvnias() const;
    int getKopecks() const;

    // Арифметичні оператори зі зміною поточного об'єкта
    Money &operator+=(const Money &other);
    Money &operator-=(const Money &other);
    Money &operator*=(int multiplier);

    // Унарний мінус
    Money operator-() const;

private:
    long long cents_ = 0;
};

// Бінарні арифметичні оператори
Money operator+(Money left, const Money &right);
Money operator-(Money left, const Money &right);

Money operator*(Money money, int multiplier);
Money operator*(int multiplier, Money money);
