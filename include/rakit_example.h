/*
 * Rakit Example: public C API.
 *
 * This header is the stable contract of the library. It follows the rules in
 * docs/c-api-rules.md. It must compile as C11 and as C++.
 */
#ifndef RAKIT_EXAMPLE_H
#define RAKIT_EXAMPLE_H

#include <stddef.h>
#include <stdint.h>

#if defined(RKEX_SHARED)
#if defined(_WIN32)
#if defined(RKEX_BUILD)
#define RKEX_API __declspec(dllexport)
#else
#define RKEX_API __declspec(dllimport)
#endif
#else
#define RKEX_API __attribute__((visibility("default")))
#endif
#else
#define RKEX_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------------
 * Version
 * ------------------------------------------------------------------------ */

/** @brief The major version of this header. */
#define RKEX_VERSION_MAJOR 0
/** @brief The minor version of this header. */
#define RKEX_VERSION_MINOR 1
/** @brief The patch version of this header. */
#define RKEX_VERSION_PATCH 0

/** @brief Casts a value to uint32_t, with a C++ cast in C++ and a C cast in C. */
#ifdef __cplusplus
#define RKEX_U32(value) static_cast<uint32_t>(value)
#else
#define RKEX_U32(value) ((uint32_t)(value))
#endif

/**
 * @brief Packs a version into 32 bits: 10 bits major, 10 bits minor, 12 bits
 * patch.
 */
#define RKEX_MAKE_VERSION(major, minor, patch)                                                     \
    ((RKEX_U32(major) << 22u) | (RKEX_U32(minor) << 12u) | RKEX_U32(patch))
/** @brief Gives the major version from a packed version. */
#define RKEX_VERSION_GET_MAJOR(version) (RKEX_U32(version) >> 22u)
/** @brief Gives the minor version from a packed version. */
#define RKEX_VERSION_GET_MINOR(version) ((RKEX_U32(version) >> 12u) & 0x3FFu)
/** @brief Gives the patch version from a packed version. */
#define RKEX_VERSION_GET_PATCH(version) (RKEX_U32(version) & 0xFFFu)

/** @brief The packed version of this header. */
#define RKEX_VERSION RKEX_MAKE_VERSION(RKEX_VERSION_MAJOR, RKEX_VERSION_MINOR, RKEX_VERSION_PATCH)

/**
 * @brief Gives the version of the compiled library.
 *
 * It does not return a result code, because it cannot fail
 * (docs/c-api-rules.md, rule 5.5). A host can compare the result with
 * RKEX_VERSION.
 *
 * @return The version of the library, packed with RKEX_MAKE_VERSION.
 */
RKEX_API uint32_t rkex_get_version(void);

/* ------------------------------------------------------------------------
 * Build options
 * ------------------------------------------------------------------------ */

/**
 * @brief Gives the build options of the compiled library.
 *
 * Build options are choices that change the compiled library, for example a
 * decoder that a build can leave out. They never change this header or the
 * ABI (docs/c-api-rules.md, section 10). A host or a language binding can use
 * this function to check what a prebuilt library can do.
 *
 * Rakit Example has no build options, so the result is always 0.
 *
 * @return A set of RKEX_BUILD_OPTION_* bits.
 */
RKEX_API uint32_t rkex_get_build_options(void);

#ifdef __cplusplus
}
#endif

#endif /* RAKIT_EXAMPLE_H */
