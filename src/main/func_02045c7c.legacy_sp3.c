/* func_02045c7c: write one key and its value to out, each preceded by the
 * separator character. */
#include <nitro/os_format.h>

extern char data_020ff8fc[];
extern int func_020aaddc(const char *s);

void func_02045c7c(const char *key, const char *value, char *out, int sep) {
    OS_SNPrintf(out, 0x1000, data_020ff8fc, sep, key, sep, value);
    func_020aaddc(out);
}
