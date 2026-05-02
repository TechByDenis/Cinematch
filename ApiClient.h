#ifndef APICLIENT_H
#define APICLIENT_H

#include "movie.h"

#include <nlohmann/json.hpp>

#include <string>
#include <string_view>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

class ApiClient {
private:
    std::string apiKey;
    static std::size_t WriteCallback(void* contents, std::size_t size, std::size_t nmemb, void* userp);
    nlohmann::json getJsonResponse(std::string_view url) const;
    std::optional<int> fetchRuntimeForMovie(int movieId) const;

public:
    explicit ApiClient(std::string key);
    std::vector<std::shared_ptr<Movie>> fetchPopularMovies() const;
    std::unordered_map<int, std::string> fetchGenres() const;
};

#endif
