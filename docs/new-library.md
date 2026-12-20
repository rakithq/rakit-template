# Make a new Rakit library

1. Make a new repository from this template (on GitHub: "Use this template"),
   or copy the files of this repository into a new repository.
2. Install the format and lint tools (see `scripts/tools-requirements.txt`),
   then run the init script with the short name, the C prefix and the display
   name:

   ```sh
   python3 -m venv .venv
   .venv/bin/pip install -r scripts/tools-requirements.txt
   export PATH="$PWD/.venv/bin:$PATH"
   sh scripts/init-library.sh audio rkau Audio
   ```

   The script renames `rakit_example` to `rakit_audio`, `rkex_` to `rkau_`,
   `RKEX_` to `RKAU_` and "Rakit Example" to "Rakit Audio", in file names and
   in file contents. It formats the C and C++ files again, because the new
   names change line lengths. Then it removes itself and this file.
3. Write a new `README.md`.
   The new library has no build options. To add one, follow
   [docs/c-api-rules.md](c-api-rules.md), section 10.
4. Build and test:

   ```sh
   cmake --workflow --preset ci-sanitize
   ```

5. Commit, push, and check that CI is green.

The libraries are independent: after step 2, the new library owns its copy of
the build files. To use a later change of the template, copy it by hand. The
files in `scripts/family-files.txt` must stay the same as in the template
([ADR 0004](adr/0004-family-files-copied-into-each-library.md)): the CI job
"Family files (against rakit-template)" gives a warning when one is not.
