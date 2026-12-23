#include <nnsys/snd.h>

extern void func_0208a6e0(void *self, int flag);

void StopStrm(void *self, int param2) {
    int flag = ((int)(*(unsigned int *)((char *)self + 0x110) << 30)) >> 31;
    if (flag == 0) {
        func_0208a6e0(self, flag);
        return;
    }
    if (param2 == 0) {
        func_0208a6e0(self, flag);
        return;
    }
    NNSi_SndFaderSet((char *)self + 0xe8, 0, param2);
    *(int *)((char *)self + 0x110) |= 0x8;
    *(int *)((char *)self + 0x150) = 0;
}
