#include "../game/ov004_core.h"

extern int func_0208dfb8(void);
extern void func_0209445c(int *src, int *dst, unsigned int count);
void func_ov004_021cb754(int a, int b) {
    Ov004Scene *s = &data_ov004_0220b2a0;
    int j, i, k;
    int v, n, m, dst;
    for (i = 0, k = 0; i < 6; i++) {
        for (j = 0; j < 32; j++) {
            s->panelTiles[k + j] = (s->panelTiles[k + j] & 0xfff) | (b << 12);
        }
        k += 32;
    }
    v = (a * 0x30) % 256;
    if (v <= 0xd0) {
        dst = func_0208dfb8() + (v / 8) * 64;
        func_0209445c((int *)s->panelTiles, (int *)dst, 0x180);
        return;
    }
    dst = func_0208dfb8() + (v / 8) * 64;
    n = 256 - v;
    m = (n * 32) / 8;
    func_0209445c((int *)s->panelTiles, (int *)dst, m * 2);
    func_0209445c((int *)(s->panelTiles + m), (int *)func_0208dfb8(), ((48 - n) * 32 / 8) * 2);
}
