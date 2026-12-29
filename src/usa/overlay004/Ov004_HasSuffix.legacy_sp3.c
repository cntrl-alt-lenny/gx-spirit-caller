#include "../game/buddy_service.h"
#include "ov004_wifi.h"

/* Runtime_GetStringLength  strlen */

/* Whether the last `length` characters are the same. */
int Ov004_HasSuffix(const char *text, const char *suffix, int length) {
    int textLength = Runtime_GetStringLength(text);
    int suffixLength = Runtime_GetStringLength(suffix);

    if (textLength < length || suffixLength < length) {
        return FALSE;
    }
    return memcmp(text + (textLength - length), suffix + (suffixLength - length), length) == 0;
}
