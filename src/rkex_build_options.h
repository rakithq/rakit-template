/*
 * The build options of Rakit Example: choices that change the compiled
 * library (docs/c-api-rules.md, section 10).
 *
 * Each source file that reads an option includes this file first. The public
 * headers never read an option, so an option never changes the C API or the
 * ABI. This file is C and C++.
 *
 * The order:
 * 1. The user config file: the file that RKEX_USER_CONFIG names, if it is
 *    set. A build that does not use the CMake files of the library sets the
 *    options there. config/rakit_example_config_example.h lists all options.
 * 2. The CMake options: the CMake files of the library give each option as
 *    RKEX_CMAKE_<NAME>. An option that the user config file also sets stops
 *    the build, so that two values never meet silently.
 * 3. The default of each option that is still not set.
 * 4. A check of each value: an unknown value stops the build.
 *
 * Rakit Example has no build options. docs/c-api-rules.md, section 10, tells
 * how to add one.
 */
#pragma once

#ifdef RKEX_USER_CONFIG
#include RKEX_USER_CONFIG
#endif
