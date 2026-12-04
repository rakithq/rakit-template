#include "rakit_example.h"
#include "rakit_test.hpp"

TEST_CASE("library reports the version of its header") {
    CHECK(rkex_get_version() == RKEX_VERSION);
}

TEST_CASE("version packs major, minor and patch into 10, 10 and 12 bits") {
    CHECK(RKEX_MAKE_VERSION(3, 25, 1027) == 0x00C19403u);
    CHECK(RKEX_MAKE_VERSION(1, 0, 0) == 0x00400000u);
    CHECK(RKEX_MAKE_VERSION(0, 1, 0) == 0x00001000u);
    CHECK(RKEX_MAKE_VERSION(0, 0, 1) == 0x00000001u);
    CHECK(RKEX_MAKE_VERSION(1023, 1023, 4095) == 0xFFFFFFFFu);
}

TEST_CASE("version unpacks major, minor and patch") {
    const uint32_t version = RKEX_MAKE_VERSION(3, 25, 1027);
    CHECK(RKEX_VERSION_GET_MAJOR(version) == 3);
    CHECK(RKEX_VERSION_GET_MINOR(version) == 25);
    CHECK(RKEX_VERSION_GET_PATCH(version) == 1027);
    CHECK(RKEX_VERSION_GET_MAJOR(0xFFFFFFFFu) == 1023);
    CHECK(RKEX_VERSION_GET_MINOR(0xFFFFFFFFu) == 1023);
    CHECK(RKEX_VERSION_GET_PATCH(0xFFFFFFFFu) == 4095);
}
