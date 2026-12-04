// Calls the heap on purpose, for the self-test of the heap check
// (rakit_add_heap_check in cmake/RakitBuild.cmake). The functions have
// external linkage, so that the compiler cannot remove the calls.
#include <cstddef>
#include <cstdlib>
#include <new>

// NOLINTNEXTLINE(misc-use-internal-linkage): external linkage keeps the call.
void* rakit_heap_check_fixture_malloc(std::size_t size) {
    // NOLINTNEXTLINE(cppcoreguidelines-no-malloc,cppcoreguidelines-owning-memory): on purpose.
    return std::malloc(size);
}

// NOLINTNEXTLINE(misc-use-internal-linkage): external linkage keeps the call.
int* rakit_heap_check_fixture_new() {
    // NOLINTNEXTLINE(cppcoreguidelines-owning-memory): the fixture calls new on purpose.
    return new int(0);
}
