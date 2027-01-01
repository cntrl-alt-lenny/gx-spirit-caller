/* Copies a string with its end to the cursor *pdst, and moves the cursor and the length *padv on.
 * NULL counts as an empty string. */
#include "game/gs_availability.h"
#include <runtime/string.h>

extern int  Runtime_GetStringLength(char *s);                       /* strlen */

void GsServerList_AppendString(char **pdst, char *src, int *padv) {
    int n;
    if (src == 0) {
        src = gGsServerEmptyString;
    }
    n = Runtime_GetStringLength(src) + 1;
    memcpy(*pdst, src, n);
    *padv += n;
    *pdst += n;
}
