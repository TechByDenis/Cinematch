cmake_minimum_required(VERSION 3.20)
project(Cinematch)

set(CMAKE_CXX_STANDARD 20)

list(APPEND CMAKE_PREFIX_PATH "/usr/local")

find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(Cinematch
        main.cpp
        movie.cpp
        ApiClient.cpp
        Recommender.cpp
        FilterEngine.cpp
        Chatbot.cpp
        movie.h
        ApiClient.h
        Recommender.h
        FilterEngine.h
        Chatbot.h
)


target_link_libraries(Cinematch PRIVATE
        CURL::libcurl
        nlohmann_json::nlohmann_json
)
