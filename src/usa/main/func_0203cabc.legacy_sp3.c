#include <nitro/mi.h>

extern void *func_0203c8b0(int);

void func_0203cabc(int arg0, void *arg1) {
    void *table = func_0203c8b0(0x10);
    Copy32(arg1, (char *)table + (arg0 << 8), 0xf0);
}
