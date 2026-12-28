#include <runtime/string.h>

typedef struct {
    char s[0x100];
} key_02060cbc_t;

extern key_02060cbc_t gGsDataReplyKeyStart;
extern int gGsDataReplyBufferIndex;
extern char gGsDataKeySeparator[];
extern char gGsDataReplyFieldBuffers[2][0x100];
extern char *strstr(char *haystack, char *needle);
extern int Runtime_GetStringLength(char *s);

char *GsData_FindReplyField(char *s, char *name) {
    key_02060cbc_t key = gGsDataReplyKeyStart;
    char *p;
    char *d;
    char *ret;

    gGsDataReplyBufferIndex ^= 1;
    strcat(key.s, name);
    strcat(key.s, gGsDataKeySeparator);
    p = strstr(s, key.s);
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
