add_library(rakit_test_runner STATIC support/rakit_test_main.cpp)
target_include_directories(rakit_test_runner PUBLIC support)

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
