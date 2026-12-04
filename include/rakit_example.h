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

#define RKEX_VERSION_MAJOR 0
#define RKEX_VERSION_MINOR 1
#define RKEX_VERSION_PATCH 0

#ifdef __cplusplus
#define RKEX_U32(value) static_cast<uint32_t>(value)
#else
#define RKEX_U32(value) ((uint32_t)(value))
#endif

/* Packs a version into 32 bits: 10 bits major, 10 bits minor, 12 bits patch. */
#define RKEX_MAKE_VERSION(major, minor, patch)                                                     \
    ((RKEX_U32(major) << 22u) | (RKEX_U32(minor) << 12u) | RKEX_U32(patch))
#define RKEX_VERSION_GET_MAJOR(version) (RKEX_U32(version) >> 22u)
#define RKEX_VERSION_GET_MINOR(version) ((RKEX_U32(version) >> 12u) & 0x3FFu)
#define RKEX_VERSION_GET_PATCH(version) (RKEX_U32(version) & 0xFFFu)

/* The version of this header. */
#define RKEX_VERSION RKEX_MAKE_VERSION(RKEX_VERSION_MAJOR, RKEX_VERSION_MINOR, RKEX_VERSION_PATCH)

/* Returns the version of the compiled library. This is the only function that
 * does not return a result code, because it cannot fail. */
RKEX_API uint32_t rkex_get_version(void);

#ifdef __cplusplus
}
#endif

#endif /* RAKIT_EXAMPLE_H */
