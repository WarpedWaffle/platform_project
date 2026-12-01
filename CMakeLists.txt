cmake_minimum_required(VERSION 3.20)
project(platform_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Use system-installed Raylib if available; otherwise fetch and build it automatically
find_package(raylib QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
            raylib
            GIT_REPOSITORY https://github.com/raysan5/raylib.git
            GIT_TAG 6.2
            GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(${PROJECT_NAME}
        main.cpp
        Globals.cpp
        Scenes.cpp
        Sprite.cpp
        SpriteGroup.cpp
        PlatformsGroup.cpp
        ScaffoldsGroup.cpp
        TransitionsGroup.cpp
        AnimationState.cpp
        AnimationHandler.cpp
        AnimationFuncs.cpp
        InputHandler.cpp
        Sequence.cpp
        TransitionRoomSequence.cpp
        GameManager.cpp
        GameCamera.cpp
        SimpleScene.cpp
        SceneManager.cpp
        ActionBox.cpp
        Conduit.cpp
        SimpleEnemy.cpp
        LevelBox.cpp
        Platform.cpp
        TransitionBox.cpp
        CameraBox.cpp
        Particle.cpp
        PolygonParticle.cpp
        EllipseParticle.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Required macOS frameworks when linking Raylib statically
if (APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE
            "-framework IOKit"
            "-framework Cocoa"
            "-framework OpenGL"
    )
endif()