#include "rakit_example.h"

#include <cstdint>

extern "C" std::uint32_t rkex_get_version(void) {
    return RKEX_VERSION;
}
