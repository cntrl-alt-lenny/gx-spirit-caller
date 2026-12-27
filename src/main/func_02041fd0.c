#include <nitro/os_format.h>
#include <runtime/string_compare.h>

extern int func_020416f8(void *self, const char *arg1, const char *value);
extern int func_020aaddc(const char *s);

extern char data_020fe7f0[];
extern char data_020fe9bc[];
extern char data_020fe9c8[];
extern char data_020fe9d0[];
extern char data_020fe9d4[];

int func_02041fd0(void *arg0) {
    char buf[8];
    char *haystack;
    char *found;
    int y;

    if (func_020416f8(arg0, data_020fe9bc, data_020fe9c8) != 0) {
        return 1;
    }

    haystack = *(char **)((char *)arg0 + 0x19f4);
    found = strstr(haystack, data_020fe7f0);
    y = func_020aaddc(found + 4);
    if (y != 0) {
        OS_SNPrintf(buf, 7, data_020fe9d0, y);

        if (func_020416f8(arg0, data_020fe9d4, buf) != 0) {
            return 1;
        }
    }
    return 0;
}
