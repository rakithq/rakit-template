#!/bin/sh
# Checks the build options of the library (docs/c-api-rules.md, section 10).
#
#   scripts/check-build-options.sh
#
# Run it in the root folder of the library. The options are the names that
# src/build_options.h gets from CMake: each RKXX_CMAKE_<NAME> there gives the
# option RKXX_<NAME>. The script checks that:
#
# - the example user config file (config/*_config_example.h) and the user
#   config file of the foreign build test (tests/foreign_build/user_config.h)
#   name each option,
# - a CMake file of the library (a CMakeLists.txt or cmake/*.cmake) sets each
#   RKXX_CMAKE_<NAME>,
# - no public header (include/) reads an option, an RKXX_CMAKE_<NAME> or
#   RKXX_USER_CONFIG in a preprocessor line, so that an option cannot change
#   the C API or the ABI. A comment can name an option.
#
# For each problem, the script prints one line.
#
# Exit status: 0 when all is in place, 1 when not, 2 when a file is missing.
set -eu

root=$(pwd)
header="$root/src/build_options.h"
test_config="$root/tests/foreign_build/user_config.h"
for file in "$header" "$test_config"; do
    if [ ! -f "$file" ]; then
        echo "check-build-options: no ${file#"$root"/}" >&2
        exit 2
    fi
done
examples=$(find "$root/config" -name '*_config_example.h' 2>/dev/null || true)
if [ -z "$examples" ] || [ "$(printf '%s\n' "$examples" | wc -l)" -ne 1 ]; then
    echo "check-build-options: need one config/*_config_example.h" >&2
    exit 2
fi
user_config=$(grep -Eo 'RK[A-Z0-9]*_USER_CONFIG' "$header" | head -n 1 || true)
if [ -z "$user_config" ]; then
    echo "check-build-options: src/build_options.h does not include RKXX_USER_CONFIG" >&2
    exit 2
fi

# True when FILE contains NAME as a whole name.
has_name() { # NAME FILE...
    name=$1
    shift
    grep -Eq "(^|[^A-Za-z0-9_])$name([^A-Za-z0-9_]|\$)" "$@"
}

# True when a preprocessor line of FILE contains NAME as a whole name. A line
# that ends with a backslash goes on in the next line.
reads_name() { # NAME FILE
    awk -v name="$1" '
        BEGIN { pattern = "(^|[^A-Za-z0-9_])" name "([^A-Za-z0-9_]|$)" }
        continued || /^[ \t]*#/ {
            if ($0 ~ pattern) found = 1
            continued = /\\$/
        }
        END { exit found ? 0 : 1 }' "$2"
}

cmake_names=$(grep -Eo 'RK[A-Z0-9]*_CMAKE_[A-Z0-9_]+' "$header" | sort -u || true)
cmake_files=$(find "$root" \( -path "$root/build" -o -path "$root/.git" \) -prune -o \
    \( -name CMakeLists.txt -o -path "$root/cmake/*.cmake" \) -type f -print)
headers=$(find "$root/include" -type f -name '*.h' | sort)

problems=0
count=0
for cmake_name in $cmake_names; do
    count=$((count + 1))
    option=$(printf '%s' "$cmake_name" | sed 's/_CMAKE_/_/')
    if ! has_name "$option" "$examples"; then
        echo "not in the example user config file: $option"
        problems=$((problems + 1))
    fi
    if ! has_name "$option" "$test_config"; then
        echo "not in tests/foreign_build/user_config.h: $option"
        problems=$((problems + 1))
    fi
    # shellcheck disable=SC2086 # the paths have no spaces
    if [ -z "$cmake_files" ] || ! has_name "$cmake_name" $cmake_files; then
        echo "not set by a CMake file: $cmake_name"
        problems=$((problems + 1))
    fi
done

for file in $headers; do
    for cmake_name in $cmake_names; do
        option=$(printf '%s' "$cmake_name" | sed 's/_CMAKE_/_/')
        for name in "$option" "$cmake_name"; do
            if reads_name "$name" "$file"; then
                echo "public header reads $name: ${file#"$root"/}"
                problems=$((problems + 1))
            fi
        done
    done
    if reads_name "$user_config" "$file"; then
        echo "public header reads $user_config: ${file#"$root"/}"
        problems=$((problems + 1))
    fi
done

if [ "$problems" -ne 0 ]; then
    exit 1
fi
echo "check-build-options: build options: $count, all in place"
