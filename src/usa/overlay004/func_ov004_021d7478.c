#include "../game/ov004_core.h"

extern void func_ov004_021c9fc4(Ov004SpriteSheet *self, int a, int x, int y, int priority, int index);
extern void func_ov004_021d6f70(int x, int y, int tile, int pal, int width);
extern void func_ov004_021d702c(int x, int y, int width, int height);
extern char data_02103fcc[];
void func_ov004_021d7478(void) {
    Ov004Scene *base = &data_ov004_0220b2a0;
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
                func_ov004_021d702c(4, base->selection * 35 + 8, 198, 32);
            else
                func_ov004_021d702c(24, 150, 158, 24);
        }
        break;
    default: return;
    }
    if (offset >= 192) return;
    left = 5 - offset;
    x = 39 - offset;
    for (i = 0, y = 10, z = 9; i < 4; y += 35, z += 35, i++) {
        func_ov004_021d6f70(x, y, i, 2, 128);
        func_ov004_021d6f70(x, y + 16, i + 5, 3, 128);
        index = base->choices[i] + ((i + (i > 0)) * 2 + 18);
        if (i == 1) {
            if (base->choices[i] != 0) index = 20;
            else index = *(int *)(data_02103fcc + 0x34) + 21;
        }
        /* &base->textWidths[i] (0x3ca4), widths[5] being the choice's text; the
         * member form does not match. */
        widths = (int *)((char *)base + (unsigned int)i * 4 + 0x3ca4);
        func_ov004_021c9fc4(&base->sprites, 2, x + 48 - widths[5] / 2, y + 13, 2, index);
        func_ov004_021c9fc4(&base->sprites, 2, x + 64 + widths[5] / 2, y + 13, 2, index);
        if (i == base->selection && base->unk9c != 0) {
            if (base->unk9c < 0)
                func_ov004_021c9fc4(&base->sprites, 2, left, z, 2, 14);
            else
                func_ov004_021c9fc4(&base->sprites, 2, 182 - offset, z, 2, 15);
        }
        if (i == 3 && base->unk3cc8 != 0) {
            func_ov004_021c9fc4(&base->sprites, 2, left, z, 2, 16);
            func_ov004_021c9fc4(&base->sprites, 2, 182 - offset, z, 2, 16);
        }
    }
    if (base->selection == 4 && base->unk9c != 0)
        func_ov004_021c9fc4(&base->sprites, 2, 25, 151, 2, 17);
    func_ov004_021d6f70(x, 156, 4, 2, 128);
}
