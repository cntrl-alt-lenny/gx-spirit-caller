#include "../game/buddy_profiles.h"
#include "../game/runtime_state.h"

extern char gGpiAlphanumericChars[];

void Gpi_MakeAlphanumericString(char *out, int n) {
    int i;

    for (i = 0; i < n; i++) {
        out[i] = gGpiAlphanumericChars[(unsigned int)rand() % 62];
    }
    out[i] = 0;
}
