/* A minimal host written in C. */
#include "rakit_example.h"

#include <stdio.h>

int main(void) {
    if (rkex_get_version() != RKEX_VERSION) {
        fprintf(stderr, "library version does not match header version\n");
        return 1;
    }
    return 0;
}
