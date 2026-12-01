cmake_minimum_required(VERSION 3.28)
project(Chip_8_Emulator CXX)

set(CMAKE_CXX_STANDARD 23)

# Emulator library
file(GLOB_RECURSE EMULATOR_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/Emulator/*.cpp")
add_library(Emulator STATIC ${EMULATOR_SOURCES})

file(GLOB_RECURSE EMULATOR_MODULES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/Emulator/*.cppm")
target_sources(Emulator PUBLIC FILE_SET CXX_MODULES FILES ${EMULATOR_MODULES})

target_include_directories(Emulator PUBLIC src/Emulator)

# UI library
file(GLOB_RECURSE UI_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/UI/*.cpp")
add_library(UI STATIC ${UI_SOURCES})

file(GLOB_RECURSE UI_MODULES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/UI/*.cppm")
target_sources(UI PUBLIC FILE_SET CXX_MODULES FILES ${UI_MODULES})

target_include_directories(UI PUBLIC src/UI)
target_link_libraries(UI PUBLIC Emulator)

# Executable
add_executable(Chip_8_Emulator src/main.cpp)
target_link_libraries(Chip_8_Emulator PRIVATE UI Emulator)

# Tests
include(CTest)
if (BUILD_TESTING)
    find_package(Catch2 3 CONFIG QUIET)
    if (NOT Catch2_FOUND)
        include(FetchContent)
        FetchContent_Declare(Catch2
                GIT_REPOSITORY https://github.com/catchorg/Catch2.git
                GIT_TAG v3.8.1
                GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable(Catch2)
    endif ()

    file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/src/Tests/*.cpp")
    file(GLOB_RECURSE TEST_MODULES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/src/Tests/*.cppm")
    add_executable(Tests ${TEST_SOURCES})
    target_sources(Tests PRIVATE FILE_SET CXX_MODULES FILES ${TEST_MODULES})
    target_link_libraries(Tests PRIVATE UI Emulator Catch2::Catch2WithMain)
    add_test(NAME Tests COMMAND Tests)
endif ()