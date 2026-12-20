#!/bin/sh
# Makes a new Rakit library from this template.
#
#   scripts/init-library.sh NAME PREFIX TITLE
#
#   NAME    short name in lower case, for example: ui, audio, renderer
#   PREFIX  C prefix in lower case, for example: rkui, rkau, rkrd
#   TITLE   display name after "Rakit", for example: UI, Audio, Renderer
#
# Run it once, in a copy of the template, before the first commit. It renames
# the "example" placeholders in file names and file contents, and removes the
# files that only the template needs.
set -eu

if [ $# -ne 3 ]; then
    echo "usage: $0 NAME PREFIX TITLE   (for example: $0 ui rkui UI)" >&2
    exit 2
fi
name=$1
prefix=$2
title=$3

case "$name" in
    *[!a-z0-9_]* | "") echo "NAME must use only a-z, 0-9 and _" >&2; exit 2 ;;
esac
case "$prefix" in
    *[!a-z0-9]* | "") echo "PREFIX must use only a-z and 0-9" >&2; exit 2 ;;
esac

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"

upper_name=$(printf '%s' "$name" | tr '[:lower:]' '[:upper:]')
upper_prefix=$(printf '%s' "$prefix" | tr '[:lower:]' '[:upper:]')

files=$(find . -type f -not -path './.git/*' -not -path './build/*' | sed 's|^\./||')
for file in $files; do
    case "$file" in
        scripts/init-library.sh | LICENSE) continue ;;
    esac
    [ -f "$file" ] || continue
    if grep -Eq 'rakit_example|rakit::example|RAKIT_EXAMPLE|rkex|RKEX|Rakit Example' "$file"; then
        sed -e "s/RAKIT_EXAMPLE/RAKIT_${upper_name}/g" \
            -e "s/rakit_example/rakit_${name}/g" \
            -e "s/rakit::example/rakit::${name}/g" \
            -e "s/RKEX/${upper_prefix}/g" \
            -e "s/rkex/${prefix}/g" \
            -e "s/Rakit Example/Rakit ${title}/g" \
            "$file" >"$file.tmp"
        mv "$file.tmp" "$file"
    fi
done

for file in $files; do
    case "$file" in
        *rakit_example* | *rkex*)
            new=$(printf '%s' "$file" | sed -e "s/rakit_example/rakit_${name}/g" \
                -e "s/rkex/${prefix}/g")
            mkdir -p "$(dirname "$new")"
            mv "$file" "$new"
            ;;
    esac
done

# The new names change line lengths and the order of includes, so format the
# C and C++ files again (docs/coding-conventions.md, section 1).
if command -v clang-format >/dev/null 2>&1; then
    find . -type f \( -name '*.c' -o -name '*.h' -o -name '*.cpp' -o -name '*.hpp' \) \
        -not -path './.git/*' -not -path './build/*' -exec clang-format -i {} +
else
    echo "clang-format not found: install the tools in scripts/tools-requirements.txt," \
        "then run clang-format -i on the C and C++ files" >&2
fi

rm -f docs/new-library.md scripts/init-library.sh
echo "Rakit ${title} is ready: target rakit_${name}, header rakit_${name}.h, prefix ${prefix}_."
echo "Next: write README.md for the new library."
