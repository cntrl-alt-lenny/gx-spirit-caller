/* 1 if all pairs of strings, and the empty string that ends them, are complete in the `n` bytes,
 * else 0. */

#include "game/server_browser.h"

int GsServerList_CheckStringPairs(signed char *s, int n) {
    while (n > 0 && *s != 0) {
        int d = GsServerList_CStringSize(s, n);
        if (d < 0) {
            return 0;
        }
        n -= d;
        s += d;
        d = GsServerList_CStringSize(s, n);
        if (d < 0) {
            return 0;
        }
        s += d;
        n -= d;
    }
    if (n == 0) {
        return 0;
    }
    return *s == 0 ? 1 : 0;
}
