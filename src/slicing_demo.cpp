#include <iostream>
#include <string>

class LibraryItem
{
public:
    virtual std::string describe() const
    {
        return "LibraryItem";
    }

    virtual ~LibraryItem() = default;
};

class Film : public LibraryItem
{
public:
    std::string describe() const override
    {
        return "Film: Interstellar";
    }
};

int main()
{
    Film film;

    LibraryItem item = film; // Object slicing

    std::cout << film.describe() << '\n';
    std::cout << item.describe() << '\n';

    return 0;
}