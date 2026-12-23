#include <nitro/mi.h>

extern void *data_0219e30c;

void func_02052600(void *a0) {
    data_0219e30c = a0;
    MI_CpuFill8(a0, 0, 0x614);
    *(short *)((char *)data_0219e30c + 0x600 + 0x10) = 0x5b9;
}
