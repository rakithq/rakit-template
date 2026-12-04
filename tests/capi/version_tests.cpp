#include "rakit_example.h"
#include "rakit_test.hpp"

TEST_CASE("library reports the version of its header") {
    CHECK(rkex_get_version() == RKEX_VERSION);
}

TEST_CASE("version packs major, minor and patch") {
    const uint32_t version = RKEX_MAKE_VERSION(3, 25, 1027);
    CHECK(RKEX_VERSION_GET_MAJOR(version) == 3);
    CHECK(RKEX_VERSION_GET_MINOR(version) == 25);
    CHECK(RKEX_VERSION_GET_PATCH(version) == 1027);
}
