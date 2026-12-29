/* A missing field yields an empty string. */

#include "../game/datagrams.h"
#include "../game/gs_data.h"

extern char gGsData_EmptyString[];

char *GsData_GetReplyField(char *s, char *name) {
    char *r = GsData_FindReplyField(s, name);
    if (r == 0) return gGsData_EmptyString;
    return r;
}
