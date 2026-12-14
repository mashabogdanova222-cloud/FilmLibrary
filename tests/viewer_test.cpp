#include <doctest/doctest.h>
#include "viewer.h"
#include <stdexcept>
#include <type_traits>
#include <string>

TEST_CASE("Viewer default constructor")
{
    Viewer viewer;
    CHECK(viewer.getName() == "Невідомий глядач");
    CHECK(viewer.getSubscriptionId() == 0);
    CHECK_FALSE(viewer.isActive());
}

TEST_CASE("Viewer shortened constructor")
{
    Viewer viewer("Maria");
    CHECK(viewer.getName() == "Maria");
    CHECK(viewer.isActive());
}

TEST_CASE("Viewer full constructor")
{
    Viewer viewer("Maria", 15, true);
    CHECK(viewer.getName() == "Maria");
    CHECK(viewer.getSubscriptionId() == 15);
    CHECK(viewer.isActive());
}

TEST_CASE("Viewer rejects empty name")
{
    CHECK_THROWS_AS(Viewer("", 1, true), std::invalid_argument);
}

TEST_CASE("Viewer rejects negative subscription ID")
{
    CHECK_THROWS_AS(Viewer("Maria", -1, true), std::invalid_argument);
}

TEST_CASE("Viewer constructor is explicit")
{
    CHECK_FALSE(std::is_convertible_v<std::string, Viewer>);
}