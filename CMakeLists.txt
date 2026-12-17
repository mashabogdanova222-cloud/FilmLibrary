
cmake_minimum_required(VERSION 3.20)

project(FilmLibrary)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Build with ASan and UBSan" OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

if(ENABLE_SANITIZERS)
    add_compile_options(
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -g
    )
    add_link_options(-fsanitize=address,undefined)
endif()

add_executable(FilmLibrary
    src/main.cpp
    src/film.cpp
    src/LibraryItem.cpp
    src/DocumentarySeries.cpp
    src/Library.cpp
    src/Loan.cpp
    src/viewer.cpp
    src/tag_list.cpp
    src/Money.cpp
)

target_include_directories(FilmLibrary PRIVATE src)

add_executable(LifetimeDemo
    lifetime_demo.cpp
    src/film.cpp
    src/LibraryItem.cpp
    src/DocumentarySeries.cpp
    src/Library.cpp
    src/Loan.cpp
    src/viewer.cpp
    src/tag_list.cpp
)

target_include_directories(LifetimeDemo PRIVATE src)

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
    tests/viewer_test.cpp
    tests/test_operators.cpp
    src/film.cpp
    src/LibraryItem.cpp
    src/DocumentarySeries.cpp
    src/Library.cpp
    src/Loan.cpp
    src/viewer.cpp
    src/tag_list.cpp
    src/Money.cpp
    tests/test_hierarchy.cpp
    tests/test_loan.cpp
    tests/lab07_tests.cpp
    tests/lab08_tests.cpp
)

target_link_libraries(FilmTests PRIVATE doctest::doctest)
target_include_directories(FilmTests PRIVATE src)

add_test(NAME FilmTests COMMAND FilmTests)
