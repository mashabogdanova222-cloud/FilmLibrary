
#include "DocumentarySeries.h"

#include <stdexcept>
#include <utility>
#include <string>

DocumentarySeries::DocumentarySeries(
    int inventoryId,
    std::string title,
    int releaseYear,
    int episodeCount)
    : LibraryItem(inventoryId, std::move(title), releaseYear),
      episodeCount_(episodeCount)
{
    if (episodeCount_ <= 0)
    {
        throw std::invalid_argument(
            "Кількість епізодів повинна бути додатною");
    }
}

int DocumentarySeries::getEpisodeCount() const noexcept
{
    return episodeCount_;
}

std::string DocumentarySeries::describe() const
{
    return "Тип: документальний серіал, ID: " +
           std::to_string(getInventoryId()) +
           ", назва: " + getTitle() +
           ", рік: " + std::to_string(getReleaseYear()) +
           ", кількість епізодів: " +
           std::to_string(episodeCount_);
}

int DocumentarySeries::loanDays() const
{
    return 30;
}

double DocumentarySeries::dailyFine() const
{
    return 0.75;
}

DocumentarySeries *DocumentarySeries::clone() const
{
    return new DocumentarySeries(*this);
}
