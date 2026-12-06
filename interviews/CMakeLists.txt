cmake_minimum_required(VERSION 3.24)

project(INTERVIEWS LANGUAGES CXX)

# file(GLOB SOURCES src/*.cpp) <- this didn't work

set(SOURCES
    src/queue.cpp
    src/move.cpp
    src/anagrams.cpp
    src/new.cpp
    src/frogjump.cpp
    src/maxprefix.cpp
    src/balance.cpp
    src/taxi_service.cpp
    src/sorting.cpp
    src/tree_traversion.cpp
    src/tree_traversion2.cpp
    src/longest_common_substr.cpp
    src/max_profit.cpp
    src/subarr_maxsum.cpp
    src/cache_alignment.cpp
    src/cache_stride.cpp
    src/cache_layout.cpp
)

add_library(${PROJECT_NAME} ${SOURCES})
add_library(sub::lib2 ALIAS ${PROJECT_NAME})

target_include_directories( ${PROJECT_NAME}
    PUBLIC ${PROJECT_SOURCE_DIR}/include
)

# std::thread in cache_alignment.cpp needs -pthread
find_package(Threads REQUIRED)
target_link_libraries(${PROJECT_NAME} PUBLIC Threads::Threads)
