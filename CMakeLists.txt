cmake_minimum_required(VERSION 3.14)
project(RpgGame VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "Minimum policy version for dependencies" FORCE)

include(FetchContent)

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(json)

FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG v2.4.11
)
FetchContent_MakeAvailable(doctest)

add_executable(rpg_game
    src/main.cpp
    src/game.cpp
    src/utils.cpp
)
target_link_libraries(rpg_game PRIVATE nlohmann_json::nlohmann_json)

configure_file(data/scenario.json ${CMAKE_CURRENT_BINARY_DIR}/scenario.json COPYONLY)

enable_testing()

add_executable(rpg_tests
    tests/test_game.cpp
    src/game.cpp
    src/utils.cpp
)
target_link_libraries(rpg_tests PRIVATE 
    nlohmann_json::nlohmann_json 
    doctest::doctest
)

add_test(NAME RpgUnitTests COMMAND rpg_tests)