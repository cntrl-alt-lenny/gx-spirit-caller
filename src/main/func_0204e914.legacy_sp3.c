/* func_0204e914: snprintf into a 0x200-byte stack buffer, append a
 * single byte + NUL, optionally append a caller string d, then hand
 * the buffer off to func_0205538c.
 *
 *   n = OS_SNPrintf(buf, 0x200, data_020ff9d4, data_020ff9dc, 3, data_020ff9e4);
 *   buf[n] = (u8)b;  buf[n+1] = 0;
 *   if (d != 0) {
 *       len2 = strlen(d);
 *       func_02094688(d, buf+n+1, len2);   -- MI_CpuCopy8 order: (src, dst, n)
 *       buf[n+1+len2] = 0;
 *   }
 *   func_0205538c(a, c, buf);
 */

#include <nitro/os_format.h>

extern int func_020aaddc(const char *s);
extern void func_02094688(const void *src, void *dst, int n);
extern int func_0205538c(void *pp, void *c, char *buf);
extern char data_020ff9d4[];
extern char data_020ff9dc[];
extern char data_020ff9e4[];

int func_0204e914(void *a, int b, void *c, char *d) {
    char buf[0x200];
    char *buf1 = buf + 1;
    int n;
    char *appendPos;

    n = OS_SNPrintf(buf, 0x200, data_020ff9d4, data_020ff9dc, 3, data_020ff9e4);
    buf[n] = (unsigned char)b;
    buf1[n] = 0;
    appendPos = buf1 + n;

    if (d != 0) {
        int len2 = func_020aaddc(d);
        func_02094688(d, appendPos, len2);
        appendPos[len2] = 0;
    }

    return func_0205538c(a, c, buf);
}
