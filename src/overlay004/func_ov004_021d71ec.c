#include "game/ov004_core.h"

extern void func_ov004_021ca0a4(Ov004SpriteSheet *self, int a, int x, int y, void *p, int index);
extern void func_ov004_021d705c(int x, int y, int tile, int pal, int width);
extern void func_ov004_021d7118(int x, int y, int width, int height);
extern int func_020342f0(void);
extern char data_021040ac[];
void func_ov004_021d71ec(void) {
    Ov004Scene *base = &data_ov004_0220b500;
    int a = 0;
    int b = 0;
    int i, x, y, index, offset;
    switch (base->step) {
    case 0: case 1: return;
    case 2: b = 256 - base->transition; break;
    case 3:
        if (base->selection >= 0 && base->busy == 0)
            func_ov004_021d7118(20, base->selection * 52 + 7, 216, 45);
        break;
    case 4: b = base->transition; break;
    case 5: a = base->transition; if (a < 0) a = -a; break;
    case 6: a = 256; break;
    }
    x = ((256 - a) * 20 + a * 208) / 256;
    for (i = 0; i < 3; i++) {
        y = (b * 192 + (256 - b) * (i * 52 + 7)) / 256;
        if (a == 256) index = i * 2; else index = i + 6;
        if (a == 0 && i == base->selection) {
            if (base->unk9c != 0) index = i + 9;
        }
        if (a == 256 && i != 0 && i == base->unk3c8c) index = i * 2 + 1;
        func_ov004_021ca0a4(&base->sprites, 2, x, y, (void *)3, index);
        if (a == 0) {
            offset = 12;
            if (base->textWidths[i] > 128)
                offset += (base->textWidths[i] - 128) / 2;
            func_ov004_021d705c(x + offset, y + 17, i, 2, 192);
        }
        if (i == 1 && func_020342f0() != 0 && (*(int *)(data_021040ac + 0x38) & 32)) {
            func_ov004_021ca0a4(&base->sprites, 2, x + 2, y + 2, (void *)2, 28);
        }
    }
}
