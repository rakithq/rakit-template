# 5. Build options and a user config header

Status: accepted (2026-12-20)

## Context

Some choices change the compiled library, for example the code that reads
glyph outlines in Rakit UI, or a decoder that a build can leave out. Before
this decision, these choices were CMake options only. A game engine with its
own build system (not CMake) compiles the source files itself, and had no
place to set them. Many C and C++ libraries for games have one optional
config file for this, for example `imconfig.h` and `IMGUI_USER_CONFIG` of
[Dear ImGui](https://github.com/ocornut/imgui/blob/master/imconfig.h).

These choices must not break the promise of the C API: a prebuilt library
must always match its public header (docs/c-api-rules.md, section 9).

This decision applies to all Rakit libraries.

## Decision

1. Each library has one optional user config file. The user sets
   `RKXX_USER_CONFIG` to the name of the file (the form of Dear ImGui). The
   other choice was a fixed file name on the include path; it can find a
   file of the same name by accident.
2. Build options are only choices that change the compiled code. Settings
   that a host gives at run time (the allocator, pool sizes, a sample rate)
   stay fields of the create description. A library starts with only the
   options that it needs now, not with all possible ones.
3. All libraries use the same form: `RKXX_<NAME>` with a value, read with
   `#if`, and `-Wundef` in the build. A misspelled name stops the build.
4. CMake options give their values on the command line, not in a generated
   header. CMake must know some choices, for example to download a
   dependency or not, so with the CMake files of the library the CMake
   option is the only way to set an option. If the user config file sets it
   too, the build stops with `#error`. Two values never meet silently.
5. Options never change the public headers or the ABI. A check script and a
   CI step that compares the default build with a build with the other
   options make sure of this.
6. `rkxx_get_build_options()` gives the options of a compiled library as
   bits. A host or a language binding can check a prebuilt library.
7. Options are part of the version promise (ADR 0003): a new option is a
   feature, and a removed or renamed option or a new default is a break.
8. A test builds the library as another build system does, with a user
   config file, and checks the result of `rkxx_get_build_options()` against
   the expected options.
9. There are no options for one platform only, because the cores already
   have no file access and no threads of their own. Each library has its own
   options and its own header: no library shares them with another.

docs/c-api-rules.md, section 10, has the rules and the steps to add an
option.

## Consequences

- An engine with its own build system sets all options in one file, and
  `config/rakit_<name>_config_example.h` shows them.
- A CMake user sets the same options with CMake options, and cannot set one
  in two places.
- A prebuilt library with any options works with the same public header.
  A function of a part that a build leaves out stays in the library and
  gives an error.
- Each option adds a few lines to `src/build_options.h`, a test with the
  other value, and a line in the `abi-options` preset.
