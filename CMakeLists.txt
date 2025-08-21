cmake_minimum_required(VERSION 3.31)
project(PortifolioAdventuresOfGameDev VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
)

FetchContent_Declare(
        nlohmann_json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.3
)

FetchContent_MakeAvailable(raylib nlohmann_json)

# Primeiro crie o executável
add_executable(PortifolioAdventuresOfGameDev
        src/main.cpp
        src/Game.cpp
        src/Game.hpp
        src/Player.cpp
        src/Player.hpp
        src/Map.cpp
        src/Map.hpp
        src/CameraController.cpp
        src/CameraController.hpp
)

# Depois configure a cópia de assets
file(GLOB_RECURSE ASSET_FILES "${CMAKE_SOURCE_DIR}/assets/*")

add_custom_command(
        TARGET PortifolioAdventuresOfGameDev POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:PortifolioAdventuresOfGameDev>/assets"
        COMMENT "Copiando assets para o diretório de build"
)

target_include_directories(PortifolioAdventuresOfGameDev PRIVATE
        ${nlohmann_json_SOURCE_DIR}/include
        include
)

target_link_libraries(PortifolioAdventuresOfGameDev PRIVATE
        raylib
        nlohmann_json::nlohmann_json
)

# Opcional: Organização no CLion
source_group("assets" FILES ${ASSET_FILES})