# The library as another build system builds it: a plain list of the source
# files, the include folders and a user config file, with none of the CMake
# files or options of the library (docs/c-api-rules.md, section 10). The tests
# rakit_example_foreign_build and rakit_example_user_config_read build this
# project with `ctest --build-and-test`.
#
# Cache variables:
#   RAKIT_SOURCE_DIR              the source folder of the library
#   RAKIT_USER_CONFIG             the user config file (RKEX_USER_CONFIG)
#   RAKIT_EXPECTED_BUILD_OPTIONS  the bits that rkex_get_build_options() must
#                                 give for the options of that file
cmake_minimum_required(VERSION 3.28)
project(rakit_example_foreign_build LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# The library does not use C++ modules, so skip the module dependency scan.
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(RAKIT_SOURCE_DIR "" CACHE PATH "The source folder of the library")
set(RAKIT_USER_CONFIG "" CACHE FILEPATH "The user config file")
set(RAKIT_EXPECTED_BUILD_OPTIONS "0U" CACHE STRING
    "The bits that rkex_get_build_options() must give")

add_library(foreign_rakit_example STATIC
    "${RAKIT_SOURCE_DIR}/src/build_options.cpp"
    "${RAKIT_SOURCE_DIR}/src/version.cpp")
target_include_directories(foreign_rakit_example
    PUBLIC "${RAKIT_SOURCE_DIR}/include"
    PRIVATE "${RAKIT_SOURCE_DIR}/src")
target_compile_definitions(foreign_rakit_example PRIVATE "RKEX_USER_CONFIG=\"${RAKIT_USER_CONFIG}\"")

add_executable(foreign_host foreign_host.c)
target_link_libraries(foreign_host PRIVATE foreign_rakit_example)
target_compile_definitions(foreign_host PRIVATE
    "RAKIT_EXPECTED_BUILD_OPTIONS=${RAKIT_EXPECTED_BUILD_OPTIONS}")
# The static library needs the C++ standard library.
set_target_properties(foreign_host PROPERTIES LINKER_LANGUAGE CXX)

enable_testing()
add_test(NAME foreign_host COMMAND foreign_host)
