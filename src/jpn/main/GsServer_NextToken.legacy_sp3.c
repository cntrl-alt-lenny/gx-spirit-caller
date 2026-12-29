#include "../game/server_list.h"

extern signed char *gGsServerTokenPosition;

signed char *GsServer_NextToken(signed char *s, int delim) {
    signed char *start;
    int c;

    if (s != 0) {
        gGsServerTokenPosition = s;
    }
    start = gGsServerTokenPosition;
    while ((c = *gGsServerTokenPosition) != 0 && c != delim) {
        gGsServerTokenPosition++;
    }
    if (gGsServerTokenPosition == start) {
        start = 0;
    }
    if (c == 0) {
        return start;
    }
    *gGsServerTokenPosition++ = 0;
    return start;
}
