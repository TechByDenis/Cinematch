#include "ApiClient.h"

#include <curl/curl.h>
#include <nlohmann/json.hpp>

#include <iostream>
#include <memory>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

using json = nlohmann::json;

ApiClient::ApiClient(std::string key) : apiKey(std::move(key)) {}

std::size_t ApiClient::WriteCallback(void* contents, std::size_t size, std::size_t nmemb, void* userp) {
    const std::size_t totalBytes = size * nmemb;
    static_cast<std::string*>(userp)->append(static_cast<char*>(contents), totalBytes);
    return totalBytes;
}

json ApiClient::getJsonResponse(std::string_view url) const {
    CURL* curl = curl_easy_init();
    std::string readBuffer;

    if (curl == nullptr) {
        std::cerr << "Failed to initialize CURL." << std::endl;
        return json{};
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.data());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    const CURLcode res = curl_easy_perform(curl);
    long httpStatusCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpStatusCode);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        std::cerr << "TMDB request failed: " << curl_easy_strerror(res) << std::endl;
        return json{};
    }

    if (httpStatusCode < 200 || httpStatusCode >= 300) {
        std::cerr << "TMDB returned HTTP status " << httpStatusCode << std::endl;
        return json{};
    }

    try {
        return json::parse(readBuffer);
    } catch (const json::parse_error& error) {
        std::cerr << "TMDB returned invalid JSON: " << error.what() << std::endl;
        return json{};
    }
}

std::optional<int> ApiClient::fetchRuntimeForMovie(int movieId) const {
    const std::string url =
        "https://api.themoviedb.org/3/movie/" + std::to_string(movieId) + "?api_key=" + apiKey;
    const json data = getJsonResponse(url);

    if (!data.is_object() || !data.contains("runtime") || data["runtime"].is_null()) {
        return std::nullopt;
    }

    return data["runtime"].get<int>();
}

std::vector<std::shared_ptr<Movie>> ApiClient::fetchPopularMovies() const {
    std::vector<std::shared_ptr<Movie>> movies;
    const std::string url = "https://api.themoviedb.org/3/movie/popular?api_key=" + apiKey;
    const json data = getJsonResponse(url);
    if (!data.is_object() || !data.contains("results") || !data["results"].is_array()) {
        return movies;
    }

    movies.reserve(data["results"].size());
    for (const auto& item : data["results"]) {
        if (!item.contains("id") || !item.contains("title") || !item.contains("vote_average")) {
            continue;
        }

        std::vector<int> genreIds;
        if (item.contains("genre_ids") && item["genre_ids"].is_array()) {
            genreIds.reserve(item["genre_ids"].size());
            for (const auto& genreId : item["genre_ids"]) {
                genreIds.push_back(genreId.get<int>());
            }
        }

        movies.push_back(std::make_shared<Movie>(
            item["id"].get<int>(),
            item["title"].get<std::string>(),
            item["vote_average"].get<double>(),
            fetchRuntimeForMovie(item["id"].get<int>()),
            std::move(genreIds)
        ));
    }

    return movies;
}

std::unordered_map<int, std::string> ApiClient::fetchGenres() const {
    std::unordered_map<int, std::string> genres;
    const std::string url = "https://api.themoviedb.org/3/genre/movie/list?api_key=" + apiKey;
    const json data = getJsonResponse(url);

    if (!data.is_object() || !data.contains("genres") || !data["genres"].is_array()) {
        return genres;
    }

    genres.reserve(data["genres"].size());
    for (const auto& genre : data["genres"]) {
        if (!genre.contains("id") || !genre.contains("name")) {
            continue;
        }

        genres.emplace(genre["id"].get<int>(), genre["name"].get<std::string>());
    }

    return genres;
}
