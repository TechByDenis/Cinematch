#include "Chatbot.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_set>

namespace {
std::string toLower(std::string value) {
    std::transform(
        value.begin(),
        value.end(),
        value.begin(),
        [](unsigned char character) { return static_cast<char>(std::tolower(character)); }
    );
    return value;
}
}

Chatbot::Chatbot(ApiClient& apiClient, const Recommender& recommender)
    : apiClient(apiClient), recommender(recommender) {}

void Chatbot::loadData() {
    genresById = apiClient.fetchGenres();
    moviePool = apiClient.fetchPopularMovies();
}

void Chatbot::displayGenres() const {
    std::vector<std::pair<int, std::string>> sortedGenres(genresById.begin(), genresById.end());
    std::ranges::sort(sortedGenres, [](const auto& left, const auto& right) {
        return left.second < right.second;
    });

    std::cout << "Genurile disponibile sunt:\n";
    for (const auto& [genreId, genreName] : sortedGenres) {
        std::cout << "  " << genreId << " -> " << genreName << '\n';
    }
}

std::vector<int> Chatbot::askGenres() const {
    displayGenres();
    std::cout << "Ce genuri ai vrea sa urmaresti? Scrie ID-urile separate prin virgula: ";

    std::string line;
    std::getline(std::cin, line);

    std::vector<int> selectedGenres;
    std::unordered_set<int> uniqueGenres;
    std::stringstream stream(line);
    std::string token;

    while (std::getline(stream, token, ',')) {
        std::stringstream tokenStream(token);
        int genreId = 0;
        if ((tokenStream >> genreId) && genresById.contains(genreId) && uniqueGenres.insert(genreId).second) {
            selectedGenres.push_back(genreId);
        }
    }

    return selectedGenres;
}

std::vector<int> Chatbot::askMoodGenres() const {
    std::cout << "Ce stare ai astazi? Alege una dintre variantele: Relaxat, Intens, Emotionant, Mind-bending\n";
    std::cout << "Starea ta: ";

    std::string mood;
    std::getline(std::cin, mood);
    mood = toLower(mood);

    if (mood == "relaxat") {
        return {35, 16};
    }
    if (mood == "intens") {
        return {28, 53};
    }
    if (mood == "emotionant") {
        return {18, 10749};
    }
    if (mood == "mind-bending" || mood == "mindbending") {
        return {878, 9648};
    }

    return {};
}

FilterEngine::MovieView Chatbot::askRuntimeFilter(const FilterEngine::MovieView& candidates) const {
    std::cout << "Vrei un film scurt (<90 min) sau o calatorie epica (>150 min)? "
                 "Scrie: scurt, epic sau orice altceva pentru indiferent: ";

    std::string option;
    std::getline(std::cin, option);
    option = toLower(option);

    if (option == "scurt") {
        return filterEngine.filterByRuntimeShort(candidates);
    }
    if (option == "epic") {
        return filterEngine.filterByRuntimeEpic(candidates);
    }

    return candidates;
}

double Chatbot::askMinimumRating() const {
    std::cout << "Cat de exigent esti? Arata-mi doar filme peste nota: ";

    double minimumRating = 0.0;
    while (!(std::cin >> minimumRating)) {
        std::cout << "Am nevoie de un numar valid. Incearca din nou: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    return minimumRating;
}

std::shared_ptr<Movie> Chatbot::askFavoriteMovie(const FilterEngine::MovieView& candidates) const {
    std::cout << "Alegere excelenta, se vede ca esti un cinefil. Uite candidatele finale:\n";
    for (std::size_t index = 0; index < candidates.size(); ++index) {
        const std::shared_ptr<Movie> movie = candidates[index].lock();
        if (movie == nullptr) {
            continue;
        }

        movie->display("[" + std::to_string(index) + "] ");
    }

    std::cout << "Spune-mi indexul filmului care te atrage cel mai mult: ";

    std::size_t selectedIndex = 0;
    while (!(std::cin >> selectedIndex) || selectedIndex >= candidates.size()) {
        std::cout << "Index invalid. Alege un numar intre 0 si " << candidates.size() - 1 << ": ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    return candidates[selectedIndex].lock();
}

void Chatbot::printRemainingCount(std::size_t count, std::string_view message) const {
    std::cout << message << ' ' << count
              << " filme care se potrivesc pana acum. Hai sa le mai filtram putin...\n";
}

void Chatbot::run() {
    std::cout << "Salut! Eu sunt Cinematch, copilotul tau de seara pentru filmul perfect.\n";
    std::cout << "Pregatesc catalogul TMDB...\n";

    loadData();
    if (genresById.empty() || moviePool.empty()) {
        std::cout << "Astazi n-am reusit sa vorbesc cu TMDB. Verifica cheia API si conexiunea la internet.\n";
        return;
    }

    FilterEngine::MovieView candidates = filterEngine.createView(moviePool);

    const std::vector<int> selectedGenres = askGenres();
    candidates = filterEngine.filterByGenres(candidates, selectedGenres);
    printRemainingCount(candidates.size(), "Perfect, dupa filtrarea pe genuri am gasit");

    const std::vector<int> moodGenres = askMoodGenres();
    candidates = filterEngine.filterByGenres(candidates, moodGenres);
    printRemainingCount(candidates.size(), "Excelent, dupa ce am inteles vibe-ul tau au ramas");

    candidates = askRuntimeFilter(candidates);
    printRemainingCount(candidates.size(), "Super, dupa preferinta de durata mai avem");

    const double minimumRating = askMinimumRating();
    candidates = filterEngine.filterByMinimumRating(candidates, minimumRating);
    std::cout << "Selectia se rafineaza frumos. Au ramas " << candidates.size() << " filme peste nota ceruta.\n";

    if (candidates.empty()) {
        std::cout << "Filtrarea a fost foarte stricta. Incearca alte criterii si sigur gasim ceva bun.\n";
        return;
    }

    const std::shared_ptr<Movie> favorite = askFavoriteMovie(candidates);
    if (favorite == nullptr) {
        std::cout << "N-am reusit sa identific filmul ales.\n";
        return;
    }

    const std::vector<const Movie*> recommendations =
        recommender.getTopRecommendations(*favorite, candidates, 3);

    std::cout << "\nAm inteles gustul tau. Iata 3 recomandari construite cu similitudine Jaccard:\n";
    for (const Movie* recommendation : recommendations) {
        if (recommendation != nullptr) {
            recommendation->display();
        }
    }

    if (recommendations.empty()) {
        std::cout << "Momentan nu am gasit recomandari suficient de apropiate.\n";
    }
}
