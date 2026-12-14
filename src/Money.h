
#pragma once

class Money
{
public:
    Money(long long hryvnias = 0, int kopecks = 0);

    long long getCents() const;
    long long getHryvnias() const;
    int getKopecks() const;

private:
    long long cents_ = 0;
};
