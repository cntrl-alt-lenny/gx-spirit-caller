/* A missing field yields an empty string. */

#include "../game/gs_request_data.h"
#include "../game/datagrams.h"
#include "../game/gs_data.h"

char *GsData_GetReplyField(char *s, char *name) {
    char *r = GsData_FindReplyField(s, name);
    if (r == 0) {
        return gGsData_EmptyString;
    }
    return r;
}
