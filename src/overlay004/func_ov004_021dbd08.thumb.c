#pragma thumb on
#include "ov004_aoss.h"
/* strlen. */
int func_ov004_021dbd08(const char *s) {
    int i;
    for (i = 0; s[i] != 0; i++) {}
    return i;
}
