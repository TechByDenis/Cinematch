#ifndef MOVIE_H
#define MOVIE_H

#include <bitset>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

class Movie {
private:
    int id;
    std::string title;
    double rating;
    std::optional<int> runtime;
    std::vector<int> genreIds;
    std::bitset<64> genreMask;

    static std::bitset<64> buildGenreMask(const std::vector<int>& genreIds);

public:
    Movie(int id, std::string title, double rating, std::optional<int> runtime, std::vector<int> genreIds);

    int getId() const;
    const std::string& getTitle() const;
    double getRating() const;
    const std::optional<int>& getRuntime() const;
    const std::vector<int>& getGenreIds() const;

    double calculateSimilarity(const Movie& other) const;
    void display(std::string_view prefix = {}) const;
};

#endif
