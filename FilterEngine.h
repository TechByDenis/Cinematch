#ifndef FILTERENGINE_H
#define FILTERENGINE_H

#include "movie.h"

#include <memory>
#include <vector>

class FilterEngine {
public:
    using MovieView = std::vector<std::weak_ptr<Movie>>;

    MovieView createView(const std::vector<std::shared_ptr<Movie>>& pool) const;
    MovieView filterByGenres(const MovieView& pool, const std::vector<int>& requiredGenres) const;
    MovieView filterByMinimumRating(const MovieView& pool, double minimumRating) const;
    MovieView filterByRuntimeShort(const MovieView& pool) const;
    MovieView filterByRuntimeEpic(const MovieView& pool) const;
};

#endif
