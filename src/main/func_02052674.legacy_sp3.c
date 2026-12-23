#include <nitro/mi.h>

extern void *data_0219e3ec;

void func_02052674(void *a0) {
    data_0219e3ec = a0;
    MI_CpuFill8(a0, 0, 0x614);
    *(short *)((char *)data_0219e3ec + 0x600 + 0x10) = 0x5b9;
}
