#include "../game/buddy_service.h"
#include <runtime/string.h>
#include "../game/dwc_http.h"

/* Runtime_GetStringLength  the length of a text */

/* Copies a field of the reply into dst. Returns 0 when it is missing or does not fit in size. */
int DwcHttp_CopyField(DwcHttp *http, const char *label, char *dst, int size) {
    char *value = DwcHttp_FindField(http, label);

    if (value == 0) {
        return 0;
    }
    if (Runtime_GetStringLength(value) >= size) {
        return 0;
    }
    strcpy(dst, value);
    return 1;
}
