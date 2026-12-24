#pragma thumb on
#include "ov004_aoss.h"

/* strlen. */
int Ov004_AossStrlen(const char *s) {
    int i;

    for (i = 0; s[i] != 0; i++) {}
    return i;
}
