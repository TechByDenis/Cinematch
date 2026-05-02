#include "Recommender.h"

#include <algorithm>
#include <queue>
#include <utility>
#include <vector>

std::vector<const Movie*> Recommender::getTopRecommendations(
    const Movie& target,
    const std::vector<std::shared_ptr<Movie>>& pool,
    int k
) const {
    using HeapEntry = std::pair<double, Movie*>;

    if (k <= 0) {
        return {};
    }

    std::priority_queue<HeapEntry> maxHeap;
    for (const auto& moviePtr : pool) {
        Movie* candidate = moviePtr.get();
        if (candidate == nullptr || candidate->getId() == target.getId()) {
            continue;
        }

        maxHeap.emplace(target.calculateSimilarity(*candidate), candidate);
    }

    std::vector<const Movie*> recommendations;
    recommendations.reserve(std::min<int>(k, static_cast<int>(maxHeap.size())));

    while (k-- > 0 && !maxHeap.empty()) {
        recommendations.push_back(maxHeap.top().second);
        maxHeap.pop();
    }

    return recommendations;
}

std::vector<const Movie*> Recommender::getTopRecommendations(
    const Movie& target,
    const std::vector<std::weak_ptr<Movie>>& pool,
    int k
) const {
    using HeapEntry = std::pair<double, Movie*>;

    if (k <= 0) {
        return {};
    }

    std::priority_queue<HeapEntry> maxHeap;
    for (const auto& weakMovie : pool) {
        const std::shared_ptr<Movie> lockedMovie = weakMovie.lock();
        Movie* candidate = lockedMovie.get();
        if (candidate == nullptr || candidate->getId() == target.getId()) {
            continue;
        }

        maxHeap.emplace(target.calculateSimilarity(*candidate), candidate);
    }

    std::vector<const Movie*> recommendations;
    recommendations.reserve(std::min<int>(k, static_cast<int>(maxHeap.size())));

    while (k-- > 0 && !maxHeap.empty()) {
        recommendations.push_back(maxHeap.top().second);
        maxHeap.pop();
    }

    return recommendations;
}
