cmake_minimum_required(VERSION 3.28)
project(CHIP-8 CXX)

set(CMAKE_CXX_STANDARD 23)

find_package(SDL3 CONFIG QUIET)
if (NOT SDL3_FOUND)
    include(FetchContent)
    FetchContent_Declare(SDL3
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG release-3.4.22
            GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(SDL3)
endif ()

# Warnings are errors
add_compile_options(
        $<$<CXX_COMPILER_ID:MSVC>:/WX>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Werror>
)

# Debug flags
if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    add_compile_options(
            $<$<CONFIG:Debug>:/Od>
            $<$<CONFIG:Debug>:/Ob0>
            $<$<CONFIG:Debug>:/Oy->
            $<$<CONFIG:Debug>:/GL->
    )
elseif (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
            $<$<CONFIG:Debug>:-O0>
            $<$<CONFIG:Debug>:-fno-inline>
            $<$<CONFIG:Debug>:-fno-optimize-sibling-calls>
            $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
            $<$<CONFIG:Debug>:-fno-lto>
    )
endif ()

set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_DEBUG FALSE)

# Interpreter library
file(GLOB_RECURSE INTERPRETER_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/Interpreter/*.cpp")
add_library(Interpreter STATIC ${INTERPRETER_SOURCES})

file(GLOB_RECURSE INTERPRETER_MODULES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/Interpreter/*.cppm")
target_sources(Interpreter PUBLIC FILE_SET CXX_MODULES FILES ${INTERPRETER_MODULES})

target_include_directories(Interpreter PUBLIC src/Interpreter)

# Frontend library
file(GLOB_RECURSE UI_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/Frontend/*.cpp")
add_library(UI STATIC ${UI_SOURCES})

file(GLOB_RECURSE UI_MODULES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/Frontend/*.cppm")
target_sources(UI PUBLIC FILE_SET CXX_MODULES FILES ${UI_MODULES})

target_include_directories(UI PUBLIC src/Frontend)
target_link_libraries(UI PUBLIC Interpreter PRIVATE SDL3::SDL3)

# Executable
add_executable(CHIP-8 src/main.cpp)
target_link_libraries(CHIP-8 PRIVATE UI Interpreter)

if (WIN32 AND TARGET SDL3::SDL3-shared)
    add_custom_command(TARGET CHIP-8 POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:CHIP-8>
            $<TARGET_FILE_DIR:CHIP-8>
            COMMAND_EXPAND_LISTS)
endif ()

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
    target_link_libraries(Tests PRIVATE UI Interpreter Catch2::Catch2WithMain)
    add_test(NAME Tests COMMAND Tests)
endif ()