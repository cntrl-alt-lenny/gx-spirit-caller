#include "ov004_wifi.h"

extern int func_020aace8(const char *text);     /* strlen */

/* Whether the last `length` characters are the same. */
int Ov004_HasSuffix(const char *text, const char *suffix, int length) {
    int textLength = func_020aace8(text);
    int suffixLength = func_020aace8(suffix);

    if (textLength < length || suffixLength < length) {
        return FALSE;
    }
    return memcmp(text + (textLength - length), suffix + (suffixLength - length), length) == 0;
}
