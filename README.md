# Rakit library template

The start point for each Rakit library (Rakit UI, Rakit Audio, ...). It
gives:

- A C++23 library with a stable C API (`include/rakit_example.h`), built with
  exceptions and RTTI off.
- CMake presets for local builds and CI (`CMakePresets.json`).
- Shared build rules: warnings, sanitizers, export macros, install rules
  (`cmake/RakitBuild.cmake`).
- A small test runner and a test program for the C API, plus a host program
  in C (`tests/`).
- A CI workflow for Windows (MSVC), Linux (GCC and Clang) and macOS (Apple
  Clang), with sanitizers (`.github/workflows/ci.yml`).
- An ABI check of the C API (`scripts/abi-check.sh`).
- The C API rules (`docs/c-api-rules.md`).

To make a new library, read [docs/new-library.md](docs/new-library.md).

## Build

Needs CMake 3.28 or later, Ninja, and a C++23 compiler (MSVC 2022, GCC 13,
Clang 17, Apple Clang 15, or later).

```sh
cmake --workflow --preset ci-sanitize     # Linux and macOS
cmake --workflow --preset ci-sanitize-msvc  # Windows, from a developer prompt
```

Other presets: `debug`, `release`, `sanitize`, `abi`. Use
`cmake --list-presets` to see all.

To run some test cases only, give a part of the name:

```sh
build/debug/tests/rakit_example_capi_tests version
```

## ABI check

```sh
sh scripts/abi-check.sh develop
```

It needs Linux and `abidiff` (package `abigail-tools`). See
[docs/c-api-rules.md](docs/c-api-rules.md), section 9.

## License

zlib. See [LICENSE](LICENSE).
