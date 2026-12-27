#include <runtime/string.h>

extern void DwcAp_DecodeShapData(int in, void *out);
extern char data_020fe550[];

int func_0203f740(int arg0) {
    char local[0x1c];
    DwcAp_DecodeShapData(arg0, local);
    return memcmp(local, data_020fe550, 8) == 0;
}
