#pragma thumb on
#include "ov004_aoss.h"
/* memcmp. */
int func_ov004_021dbe78(const void *a, const void *b, int n) {
    const u8 *p = a;
    const u8 *q = b;
    int difference = 0;
    while (n-- > 0 && (difference = *p - *q) == 0) {
        p++;
        q++;
    }
    return difference;
}
