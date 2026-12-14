#pragma once

#include "LibraryItem.h"

class DocumentarySeries final : public LibraryItem
{
public:
    DocumentarySeries(int inventoryId, std::string title,
                      int releaseYear, int episodeCount);

    int getEpisodeCount() const noexcept;

    std::string describe() const override;

private:
    int episodeCount_;
};