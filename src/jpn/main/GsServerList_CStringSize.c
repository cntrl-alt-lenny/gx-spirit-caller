/* GsServerList_CStringSize (default mwcc 2.0/sp1p5, leaf).
 * Scan up to n signed bytes for a NUL; return index+1 of the first NUL,
 * else -1. VERIFIED byte-exact vs target (no frame; addeq r0,r3,#1; bxeq lr;
 * mvn r0,#0). */
#include "../game/server_browser.h"

int GsServerList_CStringSize(signed char *s, int n) {
    int i;
    for (i = 0; i < n; i++) {
        if (s[i] == 0) {
            return i + 1;
        }
    }
    return -1;
}
