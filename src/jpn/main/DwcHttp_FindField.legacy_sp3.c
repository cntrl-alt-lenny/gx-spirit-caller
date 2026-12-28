#include <runtime/string_compare.h>
#include "../game/dwc_http.h"

/* The value of the field with this label in the reply that was parsed, or null. */
char *DwcHttp_FindField(DwcHttp *http, const char *label) {
    int i;

    for (i = 0; i < DWC_HTTP_FIELD_COUNT; i++) {
        if (http->entry[i].label == 0) {
            break;
        }
        if (strcmp((u8 *)label, (u8 *)http->entry[i].label) == 0) {
            return http->entry[i].value;
        }
    }
    return 0;
}
