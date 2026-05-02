#ifndef CHATBOT_H
#define CHATBOT_H

#include "ApiClient.h"
#include "FilterEngine.h"
#include "Recommender.h"

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

class Chatbot {
private:
    ApiClient& apiClient;
    const Recommender& recommender;
    FilterEngine filterEngine;

    std::unordered_map<int, std::string> genresById;
    std::vector<std::shared_ptr<Movie>> moviePool;

    void loadData();
    void displayGenres() const;
    std::vector<int> askGenres() const;
    std::vector<int> askMoodGenres() const;
    FilterEngine::MovieView askRuntimeFilter(const FilterEngine::MovieView& candidates) const;
    double askMinimumRating() const;
    std::shared_ptr<Movie> askFavoriteMovie(const FilterEngine::MovieView& candidates) const;
    void printRemainingCount(std::size_t count, std::string_view message) const;

public:
    Chatbot(ApiClient& apiClient, const Recommender& recommender);
    void run();
};

#endif
