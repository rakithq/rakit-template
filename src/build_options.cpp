// Rakit Example has no build options yet. A library with options sets its
// RKEX_BUILD_OPTION_* bits here from them.
#include "rkex_build_options.h" // IWYU pragma: keep

#include "rakit_example.h"

#include <cstdint>

extern "C" std::uint32_t rkex_get_build_options(void) {
    return 0;
}
