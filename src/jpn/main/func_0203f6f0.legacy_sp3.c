#include <runtime/string.h>

extern void DwcAp_DecodeShapData(int in, void *out);
extern char data_020fe470[];

int func_0203f6f0(int arg0) {
    char local[0x1c];
    DwcAp_DecodeShapData(arg0, local);
    return memcmp(local, data_020fe470, 8) == 0;
}
