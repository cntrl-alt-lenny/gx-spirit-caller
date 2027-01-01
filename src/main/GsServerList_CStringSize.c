/* The size of a string with its end, or -1 if the end is not in the first `n` bytes. */
#include "game/server_browser.h"

int GsServerList_CStringSize(signed char *s, int n) {
    int i;
    for (i = 0; i < n; i++) {
        if (s[i] == 0) {
            return i + 1;
        }
    }
    return -1;
}
