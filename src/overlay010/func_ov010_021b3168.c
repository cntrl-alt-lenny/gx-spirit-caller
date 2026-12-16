#include <nitro/types.h>

typedef struct { u32 attr01; u16 attr2; u16 pad; } Oam;
extern void func_0208e2f4(u16 *ptr, fx32 a, fx32 brightness);
int func_ov010_021b3168(Oam **out, int tile, int pal) {
    int col, row;

    if (pal > 15) pal = 15;
    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            Oam *obj = *out;
            int x = col * 64 - 16;
            int y = row * 64 + 28;
            obj->attr01 = (y & 255) | 0xc0001c00 | ((x & 511) << 16);
            obj->attr2 = (tile + col * 8 + row * 128) | 0xc00 | (pal << 12);
            (*out)++;
        }
    }
    if (pal == 15) {
        *(volatile u16 *)0x04000048 = (*(volatile u16 *)0x04000048 & ~63) | 63;
        *(volatile u16 *)0x0400004a = (*(volatile u16 *)0x0400004a & ~63) | 31;
        *(volatile u16 *)0x04000040 = 0x60fb;
        *(volatile u16 *)0x04000044 = 0x18ae;
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0xe000) | 0x2000;
        func_0208e2f4((volatile u16 *)0x04000050, 8, -8);
    } else {
        *(volatile u16 *)0x04000048 = (*(volatile u16 *)0x04000048 & ~63) | 63;
        *(volatile u16 *)0x0400004a = (*(volatile u16 *)0x0400004a & ~63) | 63;
        *(volatile u16 *)0x04000040 = 0;
        *(volatile u16 *)0x04000044 = 0xc0;
        *(volatile u32 *)0x04000000 &= ~0xe000;
    }
    return 4;
}
