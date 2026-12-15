
#include "Loan.h"

#include <utility>

Loan::Loan(
    std::string readerId,
    const LibraryItem &item,
    std::string issueDate,
    std::string returnDate)
    : readerId_(std::move(readerId)),
      item_(&item),
      issueDate_(std::move(issueDate)),
      returnDate_(std::move(returnDate))
{
}

const std::string &Loan::getReaderId() const noexcept
{
    return readerId_;
}

const LibraryItem *Loan::getItem() const noexcept
{
    return item_;
}

const std::string &Loan::getIssueDate() const noexcept
{
    return issueDate_;
}

const std::string &Loan::getReturnDate() const noexcept
{
    return returnDate_;
}

bool Loan::isReturned() const noexcept
{
    return !returnDate_.empty();
}
