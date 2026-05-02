#include "movie.h"

#include <iostream>

namespace {
std::size_t genreToBitIndex(int genreId) {
    switch (genreId) {
        case 28: return 0;
        case 12: return 1;
        case 16: return 2;
        case 35: return 3;
        case 80: return 4;
        case 99: return 5;
        case 18: return 6;
        case 10751: return 7;
        case 14: return 8;
        case 36: return 9;
        case 27: return 10;
        case 10402: return 11;
        case 9648: return 12;
        case 10749: return 13;
        case 878: return 14;
        case 10770: return 15;
        case 53: return 16;
        case 10752: return 17;
        case 37: return 18;
        default: return 63;
    }
}
}

std::bitset<64> Movie::buildGenreMask(const std::vector<int>& genreIds) {
    std::bitset<64> mask;
    for (const int genreId : genreIds) {
        mask.set(genreToBitIndex(genreId));
    }
    return mask;
}

Movie::Movie(int id, std::string title, double rating, std::optional<int> runtime, std::vector<int> genreIds)
    : id(id),
      title(std::move(title)),
      rating(rating),
      runtime(runtime),
      genreIds(std::move(genreIds)),
      genreMask(buildGenreMask(this->genreIds)) {}

int Movie::getId() const {
    return id;
}

const std::string& Movie::getTitle() const {
    return title;
}

double Movie::getRating() const {
    return rating;
}

const std::optional<int>& Movie::getRuntime() const {
    return runtime;
}

const std::vector<int>& Movie::getGenreIds() const {
    return genreIds;
}

double Movie::calculateSimilarity(const Movie& other) const {
    const std::bitset<64> intersectionMask = genreMask & other.genreMask;
    const std::bitset<64> unionMask = genreMask | other.genreMask;
    const std::size_t unionCount = unionMask.count();

    if (unionCount == 0) {
        return 1.0;
    }

    return static_cast<double>(intersectionMask.count()) / static_cast<double>(unionCount);
}

void Movie::display(std::string_view prefix) const {
    std::cout << prefix << title << " | Rating: " << rating << "/10";
    if (runtime.has_value()) {
        std::cout << " | Runtime: " << *runtime << " min";
    } else {
        std::cout << " | Runtime: unknown";
    }
    std::cout << std::endl;
}
