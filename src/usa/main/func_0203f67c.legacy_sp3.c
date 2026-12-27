#include <runtime/string.h>

extern char data_020fe470[];
extern void DwcAp_DecodeShapData(void *in, unsigned char *out);
extern void func_02094688(void *src, void *dst, int n);

void func_0203f67c(void *in, void *out) {
    unsigned char buf[0x18];

    DwcAp_DecodeShapData(in, buf);
    if (memcmp(buf, data_020fe470, 8) != 0) {
        return;
    }
    func_02094688(buf + 8, out, 10);
}
