#include <nitro/mi.h>

extern void *DwcAp_GetWorkBlock(int sel);

void func_0203cabc(int arg0, void *arg1) {
    void *table = DwcAp_GetWorkBlock(0x10);
    Copy32(arg1, (char *)table + (arg0 << 8), 0xf0);
}
