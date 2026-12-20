/*
 * An example user config file for Rakit Example.
 *
 * A build that does not use the CMake files of the library can set the build
 * options in one file of its own:
 *
 * 1. Copy this file into your project, for example as
 *    my_rakit_example_config.h.
 * 2. Remove the comment marks of the options that you want to change, and
 *    set their values.
 * 3. Compile all source files of the library with
 *    RKEX_USER_CONFIG="my_rakit_example_config.h" (for example
 *    -DRKEX_USER_CONFIG='"my_rakit_example_config.h"'), and put the folder of
 *    the file on the include path.
 *
 * With the CMake files of the library, use the CMake options instead. An
 * option that the user config file and a CMake option both set stops the
 * build. The options never change the public header or the ABI, so a host
 * needs none of them. rkex_get_build_options() tells the options of a
 * compiled library.
 *
 * Rakit Example has no build options yet.
 */
