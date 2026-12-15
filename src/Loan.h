
#pragma once

#include "LibraryItem.h"

#include <string>

class Loan
{
public:
    Loan(
        std::string readerId,
        const LibraryItem &item,
        std::string issueDate,
        std::string returnDate = "");

    const std::string &getReaderId() const noexcept;
    const LibraryItem *getItem() const noexcept;
    const std::string &getIssueDate() const noexcept;
    const std::string &getReturnDate() const noexcept;

    bool isReturned() const noexcept;

private:
    std::string readerId_;
    const LibraryItem *item_; // Неволодіюче посилання на одиницю фонду
    std::string issueDate_;
    std::string returnDate_;
};
