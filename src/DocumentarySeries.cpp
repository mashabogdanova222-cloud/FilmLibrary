#include "DocumentarySeries.h"

#include <stdexcept>
#include <utility>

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
    return LibraryItem::describe() + ", кількість епізодів: " + std::to_string(episodeCount_);
}