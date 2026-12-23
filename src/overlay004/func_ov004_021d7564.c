#include "game/ov004_core.h"

extern void func_ov004_021ca0a4(Ov004SpriteSheet *self, int a, int x, int y, void *p, int index);
extern void func_ov004_021d705c(int x, int y, int tile, int pal, int width);
extern void func_ov004_021d7118(int x, int y, int width, int height);
extern char data_021040ac[];
void func_ov004_021d7564(void) {
    Ov004Scene *base = &data_ov004_0220b500;
    int left;
    int *widths;
    int offset = 0;
    int x, y, z, i, index;

    switch (base->step) {
    case 5:
        offset = base->transition;
        if (offset < 0) offset = -offset;
        offset = 256 - offset;
        break;
    case 6:
        if (base->busy == 0) {
            if (base->selection < 4)
                func_ov004_021d7118(4, base->selection * 35 + 8, 198, 32);
            else
                func_ov004_021d7118(24, 150, 158, 24);
        }
        break;
    default: return;
    }
    if (offset >= 192) return;
    left = 5 - offset;
    x = 39 - offset;
    for (i = 0, y = 10, z = 9; i < 4; y += 35, z += 35, i++) {
        func_ov004_021d705c(x, y, i, 2, 128);
        func_ov004_021d705c(x, y + 16, i + 5, 3, 128);
        index = base->choices[i] + ((i + (i > 0)) * 2 + 18);
        if (i == 1) {
            if (base->choices[i] != 0) index = 20;
            else index = *(int *)(data_021040ac + 0x34) + 21;
        }
        /* &base->textWidths[i] (0x3ca4), widths[5] being the choice's text; the
         * member form does not match. */
        widths = (int *)((char *)base + (unsigned int)i * 4 + 0x3ca4);
        func_ov004_021ca0a4(&base->sprites, 2, x + 48 - widths[5] / 2, y + 13, (void *)2, index);
        func_ov004_021ca0a4(&base->sprites, 2, x + 64 + widths[5] / 2, y + 13, (void *)2, index);
        if (i == base->selection && base->unk9c != 0) {
            if (base->unk9c < 0)
                func_ov004_021ca0a4(&base->sprites, 2, left, z, (void *)2, 14);
            else
                func_ov004_021ca0a4(&base->sprites, 2, 182 - offset, z, (void *)2, 15);
        }
        if (i == 3 && base->unk3cc8 != 0) {
            func_ov004_021ca0a4(&base->sprites, 2, left, z, (void *)2, 16);
            func_ov004_021ca0a4(&base->sprites, 2, 182 - offset, z, (void *)2, 16);
        }
    }
    if (base->selection == 4 && base->unk9c != 0)
        func_ov004_021ca0a4(&base->sprites, 2, 25, 151, (void *)2, 17);
    func_ov004_021d705c(x, 156, 4, 2, 128);
}
