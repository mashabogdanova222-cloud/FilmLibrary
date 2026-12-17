
#include <iostream>

class LibraryItem
{
public:
    LibraryItem()
    {
        std::cout << "LibraryItem constructor\n";
    }

    virtual ~LibraryItem()
    {
        std::cout << "LibraryItem destructor\n";
    }
};

class Film : public LibraryItem
{
public:
    Film()
    {
        std::cout << "Film constructor\n";
    }

    ~Film() override
    {
        std::cout << "Film destructor\n";
    }
};

int main()
{
    LibraryItem *item = new Film();

    delete item;

    return 0;
}
