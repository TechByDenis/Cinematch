#ifndef RECOMMENDER_H
#define RECOMMENDER_H

#include "movie.h"

#include <memory>
#include <vector>

class Recommender {
public:
    std::vector<const Movie*> getTopRecommendations(
        const Movie& target,
        const std::vector<std::shared_ptr<Movie>>& pool,
        int k
    ) const;

    std::vector<const Movie*> getTopRecommendations(
        const Movie& target,
        const std::vector<std::weak_ptr<Movie>>& pool,
        int k
    ) const;
};

#endif
