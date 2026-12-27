/* Append one byte and the optional string to the formatted prefix. */

#include <nitro/os_format.h>

extern int func_020aace8(const char *s);
extern void func_02094688(const void *src, void *dst, int n);
extern int func_02055318(void *pp, void *c, char *buf);
extern char data_020ff8f4[];
extern char data_020ff8fc[];
extern char data_020ff904[];

int func_0204e8a0(void *a, int b, void *c, char *d) {
    char buf[0x200];
    char *buf1 = buf + 1;
    int n;
    char *appendPos;

    n = OS_SNPrintf(buf, 0x200, data_020ff8f4, data_020ff8fc, 3, data_020ff904);
    buf[n] = (unsigned char)b;
    buf1[n] = 0;
    appendPos = buf1 + n;

    if (d != 0) {
        int len2 = func_020aace8(d);
        func_02094688(d, appendPos, len2);
        appendPos[len2] = 0;
    }

    return func_02055318(a, c, buf);
}
