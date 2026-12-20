cmake_minimum_required(VERSION 3.28)
project(sfml_app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(sfml-app
    src/main.cpp
    src/Game.cpp
    src/Menu.cpp
)

target_link_libraries(sfml-app PRIVATE SFML::Graphics)
target_compile_definitions(sfml-app PRIVATE FONT_PATH="${CMAKE_CURRENT_SOURCE_DIR}/assets/JetBrainsMono.ttf")


enable_testing()
add_executable(lander-tests tests/test_spaceship.cpp)
target_include_directories(lander-tests PRIVATE src)
add_test(NAME spaceship COMMAND lander-tests)

add_executable(terrain-tests tests/test_terrain.cpp)
target_include_directories(terrain-tests PRIVATE src)
add_test(NAME terrain COMMAND terrain-tests)
