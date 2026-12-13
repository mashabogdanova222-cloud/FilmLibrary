cmake_minimum_required(VERSION 3.20)

project(FilmLibrary)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Wpedantic)

add_executable(FilmLibrary
    src/main.cpp
    src/film.cpp
)

include(FetchContent)
set(CMAKE_POLICY_VERSION_MINIMUM 3.10)

FetchContent_Declare(
    doctest
    URL https://github.com/doctest/doctest/archive/refs/tags/v2.4.11.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(doctest)

enable_testing()

add_executable(FilmTests
    tests/film_test.cpp
    src/Film.cpp
)

target_link_libraries(FilmTests PRIVATE doctest::doctest)
target_include_directories(FilmTests PRIVATE src)

add_test(NAME FilmTests COMMAND FilmTests)