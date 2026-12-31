/* GsServerList_AppendString -> route as GsServerList_AppendString.legacy_sp3.c (mwcc 1.2/sp4).
 * Copy a NUL-terminated string and advance two cursors: if src is null use
 * the default string gGsServerEmptyString; n = strlen(src)+1; memcpy(*pdst, src, n);
 * *padv += n; *pdst += n. VERIFIED byte-exact under sp3, incl. the
 * movs r7,r1 / ldreq r7,=data idiom and the literal pool. */
#include "../game/gs_availability.h"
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
