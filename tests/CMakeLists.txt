add_library(rakit_test_runner STATIC support/rakit_test_main.cpp)
target_include_directories(rakit_test_runner PUBLIC support)

# Self-test of the test runner.
add_executable(rakit_test_runner_cases runner/runner_cases.cpp)
target_link_libraries(rakit_test_runner_cases PRIVATE rakit_test_runner)
add_executable(rakit_test_runner_no_cases runner/no_cases.cpp)
target_link_libraries(rakit_test_runner_no_cases PRIVATE rakit_test_runner)
add_test(NAME rakit_test_runner_self_test
    COMMAND ${CMAKE_COMMAND}
        -DCASES=$<TARGET_FILE:rakit_test_runner_cases>
        -DNO_CASES=$<TARGET_FILE:rakit_test_runner_no_cases>
        -P ${CMAKE_CURRENT_SOURCE_DIR}/runner/check_runner.cmake)

# Main seam: the public C API, used the way a host uses it.
rakit_add_test(rakit_example_capi_tests
    SOURCES capi/version_tests.cpp
    LIBRARIES rakit::example)

# A C program that uses the C API. It checks that the header is valid C11 and
# that a C host can link the library.
add_executable(rakit_example_c_host capi/c_host.c)
target_link_libraries(rakit_example_c_host PRIVATE rakit::example)
set_target_properties(rakit_example_c_host PROPERTIES LINKER_LANGUAGE CXX)
add_test(NAME rakit_example_c_host COMMAND rakit_example_c_host)
