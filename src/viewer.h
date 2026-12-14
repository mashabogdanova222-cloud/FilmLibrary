#pragma once
#include <string>

class Viewer
{
public:
    Viewer();
    explicit Viewer(std::string name);
    Viewer(std::string name, int subscriptionId, bool active = true);
    ~Viewer();

    const std::string &getName() const;
    int getSubscriptionId() const;
    bool isActive() const;

private:
    std::string name_;
    const int subscriptionId_;
    bool active_ = true;
};