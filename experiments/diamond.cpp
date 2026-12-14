
#include <iostream>
#include <string>
#include <utility>

// Демонстрація проблеми ромба без virtual
namespace WithoutVirtual
{
    class Item
    {
    public:
        explicit Item(std::string id)
            : id_(std::move(id))
        {
            std::cout << "Item constructor: " << id_ << '\n';
        }

        virtual ~Item()
        {
            std::cout << "Item destructor: " << id_ << '\n';
        }

        const std::string &getId() const
        {
            return id_;
        }

    private:
        std::string id_;
    };

    class Printed : public Item
    {
    public:
        Printed() : Item("PRINTED")
        {
            std::cout << "Printed constructor\n";
        }
    };

    class Digital : public Item
    {
    public:
        Digital() : Item("DIGITAL")
        {
            std::cout << "Digital constructor\n";
        }
    };

    class EBook : public Printed, public Digital
    {
    public:
        EBook()
            : Printed(), Digital()
        {
            std::cout << "EBook constructor\n";
        }
    };
}

// Демонстрація розв'язання проблеми ромба через virtual
namespace WithVirtual
{
    class Item
    {
    public:
        explicit Item(std::string id)
            : id_(std::move(id))
        {
            std::cout << "Item constructor: " << id_ << '\n';
        }

        virtual ~Item()
        {
            std::cout << "Item destructor: " << id_ << '\n';
        }

        const std::string &getId() const
        {
            return id_;
        }

    private:
        std::string id_;
    };

    class Printed : public virtual Item
    {
    public:
        Printed() : Item("PRINTED")
        {
            std::cout << "Printed constructor\n";
        }

        ~Printed()
        {
            std::cout << "Printed destructor\n";
        }
    };

    class Digital : public virtual Item
    {
    public:
        Digital() : Item("DIGITAL")
        {
            std::cout << "Digital constructor\n";
        }

        ~Digital()
        {
            std::cout << "Digital destructor\n";
        }
    };

    class EBook : public Printed, public Digital
    {
    public:
        EBook()
            : Item("EB-000"), Printed(), Digital()
        {
            std::cout << "EBook constructor\n";
        }

        ~EBook()
        {
            std::cout << "EBook destructor\n";
        }
    };
}

int main()
{
    std::cout << "===== WITHOUT VIRTUAL =====\n";

    {
        WithoutVirtual::EBook ebook;

        std::cout << "Object size: "
                  << sizeof(ebook) << '\n';

        std::cout << "Printed ID: "
                  << ebook.WithoutVirtual::Printed::getId() << '\n';

        std::cout << "Digital ID: "
                  << ebook.WithoutVirtual::Digital::getId() << '\n';

        // Наступний виклик був би неоднозначним:
        // ebook.getId();

        // Так само неоднозначне перетворення:
        // WithoutVirtual::Item* item = &ebook;
    }

    std::cout << "\n===== WITH VIRTUAL =====\n";

    {
        WithVirtual::EBook ebook;

        std::cout << "Object size: "
                  << sizeof(ebook) << '\n';

        WithVirtual::Item *item = &ebook;

        std::cout << "Shared base ID: "
                  << item->getId() << '\n';
    }

    return 0;
}
