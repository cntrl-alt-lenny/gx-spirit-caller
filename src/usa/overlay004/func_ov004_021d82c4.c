#include "../game/ov004_core.h"

extern char *func_0202c06c(int id);
extern void func_ov004_021c9cf4(void *, void *, int, int);
extern void func_ov004_021c9e10(int selfv);
extern void func_ov004_021c9fc4(Ov004SpriteSheet *sheet, int a, int x, int y, int priority, int index);
extern void func_ov004_021d6e34(int a, char *b, int c);
extern void func_ov004_021d7100(void);
extern void func_ov004_021d7354(int arg0);
extern void func_ov004_021d7478(void);
extern void func_ov004_021d7b98(void);
extern void func_ov004_021d7e40(void);

int func_ov004_021d82c4(void) {
    Ov004Scene *b = &data_ov004_0220b2a0;
    int i;
    int v;
    b->unka0 = 0;
    b->unk9c = 0;
    data_ov004_0220b2a0.unk3c8c = 0;
    switch (b->step) {
    case 2:
        b->transition += 8;
        if (b->transition >= 0x100) { b->step = 3; b->transition = 0; }
        break;
    case 3:
        func_ov004_021c9e10(0xe1);
        func_ov004_021d7b98();
        break;
    case 4:
        b->transition += 8;
        if (b->transition >= 0x100) { b->step = 0; b->transition = 0; }
        break;
    case 5:
        b->transition += 8;
        if (b->transition == -0x40) {
            for (i = 0; i < 3; i++)
                func_ov004_021d6e34(i, func_0202c06c(i + 0x3c4), 0xc0);
        }
        if (b->transition == 0x40) func_ov004_021d7354(-1);
        b->selection = -1;
        if (b->transition == 0) b->step = 3;
        else if (b->transition >= 0x100) { b->step = 6; b->transition = 0; }
        break;
    case 6:
        func_ov004_021c9e10(0xe0);
        func_ov004_021d7e40();
        break;
    }
    func_ov004_021d7100();
    func_ov004_021d7478();
    switch (b->step) {
    case 0: case 1: v = 0x100; break;
    case 2: v = 0x100 - b->transition; break;
    case 4: v = b->transition; break;
    default: v = 0; break;
    }
    func_ov004_021c9fc4(&b->sprites, 2, 0xe0, 0xa4 + (v * 0x20) / 0x100, 2, 0xc + (b->unka0 == 1));
    switch (b->step) {
    case 5:
        v = b->transition;
        if (v < 0) v = -v;
        *(volatile int *)0x0400101c = -v & 0x1ff;
        break;
    case 6: *(volatile int *)0x0400101c = 0x100; break;
    default: *(volatile int *)0x0400101c = 0; break;
    }
    func_ov004_021c9cf4((void *)0x05000638, &b->palette[12], 4, 0x00600100);
    return 0;
}
