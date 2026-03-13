cmake_minimum_required(VERSION 3.28)
project(CMakeSFMLProject LANGUAGES CXX)
include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
FetchContent_Declare(SFML GIT_REPOSITORY https://github.com/SFML/SFML.git GIT_TAG 3.0.2)
FetchContent_MakeAvailable(SFML)
include_directories(include)
add_executable(proga
    source/main.cpp
    source/core/Application.cpp
    source/core/IWindowKeeper.cpp 
    source/core/MyFont.cpp
    source/states/SelectState.cpp
    source/states/ExitState.cpp
    source/states/GameState.cpp
    source/ui/Button.cpp
    source/ui/Menu.cpp
    source/command/ExitCommand.cpp
    source/command/ChangeStateCommand.cpp
    source/command/GameCommand.cpp
    source/entities/IEntity.cpp
    source/maze/Wall.cpp 
    source/maze/Room.cpp
    source/maze/Maze.cpp 
    source/entities/Food.cpp 
    source/entities/Enemy.cpp
    source/entities/GameContext.cpp)
set_target_properties(proga PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS ON)
target_link_libraries(proga PRIVATE SFML::System SFML::Window SFML::Graphics)

add_custom_command(
    TARGET proga POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/include/assets
            $<TARGET_FILE_DIR:proga>/assets
)