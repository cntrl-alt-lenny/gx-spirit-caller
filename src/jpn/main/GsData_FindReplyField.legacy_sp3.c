#include "../game/gs_data.h"
#include <runtime/string_compare.h>
#include "../game/reply_key.h"

#include <runtime/string.h>

extern int gGsDataReplyBufferIndex;
extern char gGsDataKeySeparator[];
extern char gGsDataReplyFieldBuffers[2][0x100];
extern int Runtime_GetStringLength(char *s);

char *GsData_FindReplyField(char *s, char *name) {
    key_02060cbc_t key = gGsDataReplyKeyStart;
    char *p;
    char *d;
    char *ret;

    gGsDataReplyBufferIndex ^= 1;
    strcat(key.s, name);
    strcat(key.s, gGsDataKeySeparator);
    p = (char *)strstr((unsigned char *)s, (const unsigned char *)key.s);
    if (p == 0) {
        return 0;
    }
    p += Runtime_GetStringLength(key.s);
    ret = gGsDataReplyFieldBuffers[gGsDataReplyBufferIndex];
    d = ret;
    while (*p != 0 && *p != '\\') {
        *d++ = *p++;
    }
    *d = 0;
    return ret;
}
