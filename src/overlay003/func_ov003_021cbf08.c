#include <nitro/g2.h>
#include <nitro/mi.h>

typedef struct { int pad[3]; int count; } State;
extern int func_02036590(unsigned int id, int arg);
int func_ov003_021cbf08(State *s) {
    unsigned short *a = G2_GetBG0ScrPtr();
    unsigned short *b = G2S_GetBG0ScrPtr();
    int n, y, x;
    if (s->count == 0) func_02036590(0x8f00000, 0x20);
    s->count += s->count < 0x40;
    for (y = 23; y >= 0; y--) {
        for (x = 0; x < 32; x++) {
            n = (s->count >> 1) - (23-y);
            if (n > 0 && n <= 8) a[y*32+x] = (10-n) | 0x2800;
            if (n > 0 && n <= 8) b[(23-y)*32+x] = (10-n) | 0x2000;
        }
    }
    if (s->count < 0x40) return 0;
    MIi_CpuClearFast(0, a, 0x800);
    MIi_CpuClearFast(0, b, 0x800);
    s->count = 0;
    return 1;
}

