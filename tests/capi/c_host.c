/* A minimal host written in C. */
#include "rakit_example.h"

#include <stdio.h>

int main(void) {
    if (rkex_get_version() != RKEX_VERSION) {
        fprintf(stderr, "library version does not match header version\n");
        return 1;
    }
    /* The C linkage of the build options function. */
    (void)rkex_get_build_options();
    return 0;
}
