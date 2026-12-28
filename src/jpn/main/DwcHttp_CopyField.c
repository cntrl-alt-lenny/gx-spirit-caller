#include <runtime/string.h>
#include "../game/dwc_http.h"

extern int func_020aace8(const char *s); /* the length of a text */

/* Copies a field of the reply into dst. Returns 0 when it is missing or does not fit in size. */
int DwcHttp_CopyField(DwcHttp *http, const char *label, char *dst, int size) {
    char *value = DwcHttp_FindField(http, label);

    if (value == 0) {
        return 0;
    }
    if (func_020aace8(value) >= size) {
        return 0;
    }
    strcpy(dst, value);
    return 1;
}
