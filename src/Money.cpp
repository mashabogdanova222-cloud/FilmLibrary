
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
