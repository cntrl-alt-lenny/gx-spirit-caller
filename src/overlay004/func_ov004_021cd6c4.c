/* func_ov004_021cd6c4: draw the first list: its five rows, two cleared lines of the map below them,
 * the scroll bar when there are four rows or more, and one step of the slide in or out. */
#include "game/ov004_core.h"

extern void *func_0201d030(void);
extern int func_0208e0a0(void);
extern void func_02094504(int value, int dest, int size);
extern unsigned int func_ov000_021abe54(void *p);
extern void func_ov004_021ca0a4(Ov004SpriteSheet *sheet, int a, int x, int y, void *p, int index);
extern void func_ov004_021cbf60(int on);
extern void func_ov004_021cced8(int row);
extern void func_ov004_021cd3b4(void);

static inline int GetMapRow(int row) { return func_0208e0a0() + row * 64; }
static inline void setScroll(int x, int y) { *(volatile u32 *)0x04001018 = (x & 0x1ff) | ((y << 16) & 0x1ff0000); }

void func_ov004_021cd6c4(void) {
    Ov004Scene *s = &data_ov004_0220b500;
    int i;
    int row;
    for (i = 0; i < 5; i++) func_ov004_021cced8((s->scroll - 8) / 48 + i);
    row = (((s->scroll - 8) / 48 + 5) * 48 % 256) / 8;
    func_02094504(0, GetMapRow(row), 0x40);
    func_02094504(0, GetMapRow((row + 1) % 32), 0x40);
    func_ov004_021cd3b4();
    setScroll(-s->slide, (s->scroll - 32) & 0xff);
    if (s->slide <= 256 && s->unk98 >= 4) {
        func_ov004_021ca0a4(&s->sprites, 2, 0xe4, 0x22, (void *)1, 8);
        func_ov004_021ca0a4(&s->sprites, 2, 0xe5, 0x23, (void *)1, (s->scrollBar.action == 1) + 2);
        func_ov004_021ca0a4(&s->sprites, 2, 0xe5, func_ov000_021abe54(&s->scrollBar), (void *)1, (s->scrollBar.action == 3) + 6);
        func_ov004_021ca0a4(&s->sprites, 2, 0xe5, 0xaa, (void *)1, (s->scrollBar.action == 5) + 4);
    }
    if (func_0201d030() == (void *)4) {
        if (s->slide < 512) s->slide += 64;
        if (s->slide == 256) func_ov004_021cbf60(1);
    } else {
        if (s->slide > 0) s->slide -= 64;
        if (s->slide == 256) func_ov004_021cbf60(0);
    }
    s->unkac = s->unka8;
}
