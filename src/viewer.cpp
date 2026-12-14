#include "viewer.h"
#include <iostream>
#include <stdexcept>
#include <utility>

namespace
{
    int viewerCount = 0;
}

Viewer::Viewer()
    : Viewer("Невідомий глядач", 0, false) {}

Viewer::Viewer(std::string name)
    : Viewer(std::move(name), 0, true) {}

Viewer::Viewer(std::string name, int subscriptionId, bool active)
    : name_(std::move(name)),
      subscriptionId_(subscriptionId),
      active_(active)
{
    if (name_.empty())
    {
        throw std::invalid_argument("Ім'я глядача не може бути порожнім");
    }
    if (subscriptionId_ < 0)
    {
        throw std::invalid_argument("ID абонемента не може бути від'ємним");
    }

    ++viewerCount;
    std::clog << "Конструктор Viewer: " << name_
              << ", об'єктів: " << viewerCount << '\n';
}

Viewer::~Viewer()
{
    --viewerCount;
    std::clog << "Деструктор Viewer: " << name_
              << ", об'єктів: " << viewerCount << '\n';
}

const std::string &Viewer::getName() const
{
    return name_;
}

int Viewer::getSubscriptionId() const
{
    return subscriptionId_;
}

bool Viewer::isActive() const
{
    return active_;
}