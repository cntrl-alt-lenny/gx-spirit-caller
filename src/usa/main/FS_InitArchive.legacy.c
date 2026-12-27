/* FS_InitArchive: Family G memset + gotcha-17 volatile re-read tail. */
#include <nitro/mi.h>

struct V810 {
    int f0, f4, f8;
    volatile int f12, f16, f20, f24;
};

void FS_InitArchive(struct V810 *self) {
    MI_CpuFill8(self, 0, 92);
    self->f16 = 0;
    self->f12 = self->f16;
    self->f24 = 0;
    self->f20 = self->f24;
}
