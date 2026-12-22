<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/logo/rakit-template-wordmark-dark.svg">
  <img alt="Rakit library template" src="docs/images/logo/rakit-template-wordmark-light.svg" height="72">
</picture>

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
- CodeQL code scanning of the C and C++ code and of the workflows
  (`.github/workflows/codeql.yml`).
- An ABI check of the C API (`scripts/abi-check.sh`), also between the
  build options.
- Build options with an optional user config header
  (`src/rkex_build_options.h`, `config/`), and a test that builds the
  library as another build system does (`tests/foreign_build`).
- A desktop module with the shared desktop file code: read a whole file
  from a UTF-8 path, and a file watch for hot reload (`src/desktop/`,
  [ADR 0005](docs/adr/0005-desktop-helpers-as-family-files.md)). No core
  file includes it, and a test checks this
  (`scripts/check-desktop-includes.sh`).
- A format check and clang-tidy, with pinned tool versions
  (`scripts/check-format.sh`, `scripts/run-clang-tidy.sh`).
- The C API rules (`docs/c-api-rules.md`) and the coding conventions
  (`docs/coding-conventions.md`).

To make a new library, read [docs/new-library.md](docs/new-library.md).

A new library has its own logo. Replace the files in `docs/images/logo/` with
the files of the library from the
[brand folder](https://github.com/rakithq/.github/tree/main/brand), and change
the paths and the `alt` text at the top of `README.md`.

## Build

Needs CMake 3.28 or later, Ninja, and a C++23 compiler with `std::expected`
(MSVC 2022 17.3, GCC 13, Clang 19, Apple Clang 15, or later).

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

## Build options

Build options are choices that change the compiled library, for example a
decoder that a build can leave out. They never change the public header or
the ABI. With the CMake files of the library, set them with CMake options.
With another build system, set them in a user config file:
[config/rakit_example_config_example.h](config/rakit_example_config_example.h)
tells how. `rkex_get_build_options()` gives the options of a compiled
library. Rakit Example has no build options; to add one, read
[docs/c-api-rules.md](docs/c-api-rules.md), section 10.

## Code style

Read [docs/coding-conventions.md](docs/coding-conventions.md). To check the
format and run clang-tidy with the same tool versions as CI:

```sh
python3 -m venv .venv
.venv/bin/pip install -r scripts/tools-requirements.txt
export PATH="$PWD/.venv/bin:$PATH"
scripts/check-format.sh
CC=clang CXX=clang++ cmake --preset ci-sanitize -B build/clang
cmake --build build/clang
scripts/run-clang-tidy.sh build/clang
```

## Benchmarks

The C API benchmarks and the CI compare with the base commit and the last
release are in [docs/benchmarks.md](docs/benchmarks.md).

## ABI check

```sh
sh scripts/abi-check.sh develop
sh scripts/abi-check.sh --options
```

It needs Linux, Python 3, and `abidiff` and `abidw` (package
`abigail-tools`). See
[docs/c-api-rules.md](docs/c-api-rules.md), sections 9 and 10.

## Releases

Each release has a tag `vX.Y.Z` on `main`, and `CHANGELOG.md` tells what
changed. The steps to make a release are in
[docs/releasing.md](docs/releasing.md).

## License

zlib. See [LICENSE](LICENSE).
