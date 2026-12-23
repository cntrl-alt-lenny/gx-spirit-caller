/* func_ov004_021cd5e4: draw the first list: its five rows, two cleared lines of the map below them,
 * the scroll bar when there are four rows or more, and one step of the slide in or out. */
#include "../game/ov004_core.h"

extern void *func_0201cfdc(void);
extern int func_0208dfb8(void);
extern void func_02094410(int value, void *dest, int size);
extern unsigned int func_ov000_021abd74(void *p);
extern void func_ov004_021c9fc4(Ov004SpriteSheet *sheet, int a, int x, int y, int priority, int index);
extern void func_ov004_021cbe80(int on);
extern void func_ov004_021ccdf8(int row);
extern void func_ov004_021cd2d4(void);

static inline void *GetMapRow(int row) { return (void *)(func_0208dfb8() + row * 64); }
static inline void setScroll(int x, int y) { *(volatile u32 *)0x04001018 = (x & 0x1ff) | ((y << 16) & 0x1ff0000); }

void func_ov004_021cd5e4(void) {
    Ov004Scene *s = &data_ov004_0220b2a0;
    int i;
    int row;
    for (i = 0; i < 5; i++) func_ov004_021ccdf8((s->scroll - 8) / 48 + i);
    row = (((s->scroll - 8) / 48 + 5) * 48 % 256) / 8;
    func_02094410(0, GetMapRow(row), 0x40);
    func_02094410(0, GetMapRow((row + 1) % 32), 0x40);
    func_ov004_021cd2d4();
    setScroll(-s->slide, (s->scroll - 32) & 0xff);
    if (s->slide <= 256 && s->unk98 >= 4) {
        func_ov004_021c9fc4(&s->sprites, 2, 0xe4, 0x22, 1, 8);
        func_ov004_021c9fc4(&s->sprites, 2, 0xe5, 0x23, 1, (s->scrollBar.action == 1) + 2);
        func_ov004_021c9fc4(&s->sprites, 2, 0xe5, func_ov000_021abd74(&s->scrollBar), 1, (s->scrollBar.action == 3) + 6);
        func_ov004_021c9fc4(&s->sprites, 2, 0xe5, 0xaa, 1, (s->scrollBar.action == 5) + 4);
    }
    if (func_0201cfdc() == (void *)4) {
        if (s->slide < 512) s->slide += 64;
        if (s->slide == 256) func_ov004_021cbe80(1);
    } else {
        if (s->slide > 0) s->slide -= 64;
        if (s->slide == 256) func_ov004_021cbe80(0);
    }
    s->unkac = s->unka8;
}
