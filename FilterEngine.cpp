#include "FilterEngine.h"

#include <algorithm>

FilterEngine::MovieView FilterEngine::createView(const std::vector<std::shared_ptr<Movie>>& pool) const {
    MovieView view;
    view.reserve(pool.size());

    for (const auto& moviePtr : pool) {
        if (moviePtr != nullptr) {
            view.push_back(moviePtr);
        }
    }

    return view;
}

FilterEngine::MovieView FilterEngine::filterByGenres(
    const MovieView& pool,
    const std::vector<int>& requiredGenres
) const {
    if (requiredGenres.empty()) {
        return pool;
    }

    MovieView filtered;
    filtered.reserve(pool.size());

    for (const auto& weakMovie : pool) {
        const std::shared_ptr<Movie> movie = weakMovie.lock();
        if (movie == nullptr) {
            continue;
        }

        const auto& movieGenres = movie->getGenreIds();
        const bool matches = std::all_of(
            requiredGenres.begin(),
            requiredGenres.end(),
            [&movieGenres](int requiredGenre) {
                return std::find(movieGenres.begin(), movieGenres.end(), requiredGenre) != movieGenres.end();
            }
        );

        if (matches) {
            filtered.push_back(movie);
        }
    }

    return filtered;
}

FilterEngine::MovieView FilterEngine::filterByMinimumRating(const MovieView& pool, double minimumRating) const {
    MovieView filtered;
    filtered.reserve(pool.size());

    for (const auto& weakMovie : pool) {
        const std::shared_ptr<Movie> movie = weakMovie.lock();
        if (movie != nullptr && movie->getRating() >= minimumRating) {
            filtered.push_back(movie);
        }
    }

    return filtered;
}

FilterEngine::MovieView FilterEngine::filterByRuntimeShort(const MovieView& pool) const {
    MovieView filtered;
    filtered.reserve(pool.size());

    for (const auto& weakMovie : pool) {
        const std::shared_ptr<Movie> movie = weakMovie.lock();
        if (movie != nullptr && movie->getRuntime().has_value() && *movie->getRuntime() < 90) {
            filtered.push_back(movie);
        }
    }

    return filtered;
}

FilterEngine::MovieView FilterEngine::filterByRuntimeEpic(const MovieView& pool) const {
    MovieView filtered;
    filtered.reserve(pool.size());

    for (const auto& weakMovie : pool) {
        const std::shared_ptr<Movie> movie = weakMovie.lock();
        if (movie != nullptr && movie->getRuntime().has_value() && *movie->getRuntime() > 150) {
            filtered.push_back(movie);
        }
    }

    return filtered;
}
