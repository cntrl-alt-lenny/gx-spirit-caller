#include "../game/ov004_core.h"

extern int func_0208dfb8(void);
extern void func_0209445c(int *src, int *dst, unsigned int count);
static inline void copyRows(Ov004Scene *self, int idx) {
    int n, row;
    u16 *base;
    row = (idx * 0x30) % 256;
    if (row <= 0xd0) {
        base = (u16 *)func_0208dfb8();
        base += (row / 8) * 32;
        func_0209445c((int *)self->panelTiles, (int *)base, 0x180);
    } else {
        base = (u16 *)func_0208dfb8();
        n = 0x100 - row;
        base += (row / 8) * 32;
        func_0209445c((int *)self->panelTiles, (int *)base, ((n * 32) / 8) * 2);
        base = (u16 *)func_0208dfb8();
        func_0209445c((int *)(self->panelTiles + (n * 32) / 8), (int *)base, (((0x30 - n) * 32) / 8) * 2);
    }
}

void func_ov004_021d9fa8(int idx, int pal) {
    Ov004Scene *self = &data_ov004_0220b2a0;
    int j, i, start;
    for (i = 0, start = 0; i < 6; i++, start += 32) {
        for (j = 0; j < 32; j++) {
            self->panelTiles[start + j] = (self->panelTiles[start + j] & 0xfff) | (pal << 12);
        }
    }
    copyRows(self, idx);
}
