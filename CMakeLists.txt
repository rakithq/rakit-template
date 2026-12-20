cmake_minimum_required(VERSION 3.28)

# The public header holds the version number.
file(STRINGS "${CMAKE_CURRENT_LIST_DIR}/include/rakit_example.h" _version_lines
    REGEX "^#define RKEX_VERSION_(MAJOR|MINOR|PATCH) +[0-9]+")
foreach(_line IN LISTS _version_lines)
    if(_line MATCHES "^#define RKEX_VERSION_(MAJOR|MINOR|PATCH) +([0-9]+)")
        set(_version_${CMAKE_MATCH_1} "${CMAKE_MATCH_2}")
    endif()
endforeach()

project(rakit_example
    VERSION ${_version_MAJOR}.${_version_MINOR}.${_version_PATCH}
    DESCRIPTION "Rakit Example"
    LANGUAGES C CXX)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(RakitBuild)

option(RAKIT_EXAMPLE_BUILD_TESTS "Build the tests of Rakit Example" ${PROJECT_IS_TOP_LEVEL})
option(RAKIT_EXAMPLE_BUILD_BENCHMARKS "Build the benchmarks of the C API (for development only)" OFF)

add_library(rakit_example
    src/build_options.cpp
    src/version.cpp)
add_library(rakit::example ALIAS rakit_example)
rakit_configure_library(rakit_example PREFIX RKEX VERSION ${PROJECT_VERSION})

# Desktop helpers: the shared desktop file code (the desktop family files of
# docs/adr/0005-desktop-helpers-as-family-files.md). The only module that
# calls the operating system, so the core does not use it. A library adds its
# public desktop API to this target and installs it as rakit_configure_library
# does.
add_library(rakit_example_desktop STATIC
    src/desktop/file_system.cpp
    src/desktop/native_path.cpp
    src/desktop/watch_list.cpp)
target_include_directories(rakit_example_desktop PRIVATE src)

if(RAKIT_EXAMPLE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(RAKIT_EXAMPLE_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
