#include "../game/buddy_service.h"
#include <runtime/string.h>
#include "../game/dwc_http.h"

/* Runtime_GetStringLength  the length of a text */

extern char gDwcHttpAllocLabelTag[]; /* "ALLOC result->entry[i].label" */
extern char gDwcHttp_AllocValueTag[]; /* "ALLOC result->entry[i].value" */
extern char gDwcHttpFreeEntryLabelTag[]; /* "FREE result->entry[i].label" */
extern char gDwcHttp_FreeValueTag[]; /* "FREE result->entry[i].value" */

/* Appends copies of label and value. Returns 0 on failure. A list that is exactly full is still
 * written to: the test is count > capacity. */
int DwcHttp_AddResponseField(DwcHttp *http, DwcHttpResult *result, const char *label,
                             const char *value) {
    DwcHttpAllocFunc allocFunc = http->params.alloc;
    DwcHttpFreeFunc freeFunc = http->params.free;

    if (result->count > result->capacity) {
        return 0;
    }
    result->entry[result->count].label = allocFunc(gDwcHttpAllocLabelTag, Runtime_GetStringLength(label) + 1);
    if (result->entry[result->count].label != 0) {
        result->entry[result->count].value = allocFunc(gDwcHttp_AllocValueTag, Runtime_GetStringLength(value) + 1);
        if (result->entry[result->count].value != 0) {
            strcpy(result->entry[result->count].label, label);
            strcpy(result->entry[result->count].value, value);
            result->count++;
            return 1;
        }
    }
    if (result->entry[result->count].label != 0) {
        freeFunc(gDwcHttpFreeEntryLabelTag, result->entry[result->count].label, 0);
        result->entry[result->count].label = 0;
    }
    if (result->entry[result->count].value != 0) {
        freeFunc(gDwcHttp_FreeValueTag, result->entry[result->count].value, 0);
        result->entry[result->count].value = 0;
    }
    return 0;
}
