#include <nitro/mi.h>

struct F0207f8a0 {
    char pad0[4];
    int f4;
    int f8;
};

void NNSi_G2dSrtcSetInitialValue(struct F0207f8a0 *self) {
    MIi_CpuClear16(0, &self->f4, 24);
    self->f4 = 4096;
    self->f8 = 4096;
}
