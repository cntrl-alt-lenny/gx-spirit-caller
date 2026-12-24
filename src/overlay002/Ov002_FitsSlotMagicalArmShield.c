#include "ov002_core.h"

/* Ov002_FitsSlotMagicalArmShield (ov002): guard chain over a slot table.
 * index>=5 or slot==obj->b0 reject; else check cf1a4 halfword nonzero,
 * then the 13-bit flags bitfield at row+0x30; then func_ov002_021c1ef0,
 * the cd3f4.f0/f1c pair-match reject, Ov002_CanChangeControl, and finally
 * func_ov002_021c1e44 (INVERTED: returns 1 only when 021c1e44 is 0). */
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern char gOv002_Battle[];
extern int Ov002_CanChangeControl(int slot, int index, int kind);
extern int func_ov002_021c1e44(struct Ov002Self *self, int player, int idx);
extern int func_ov002_021c1ef0(struct Ov002Self *self, int player, int idx);

struct Slot13_021eaf7c { unsigned int flags : 13; };

int Ov002_FitsSlotMagicalArmShield(struct Ov002Self *obj, int slot, int index)
{
    int half;
    int row;

    if (index >= 5)
        return 0;
    if (slot == obj->b0)
        return 0;

    half = (slot & 1) * 0x868;
    row = index * 0x14;

    if (*(unsigned short *)(data_ov002_022cf1a4 + half + row) == 0)
        return 0;

    {
        char *base = data_ov002_022cf16c + half;
        char *p = base + 0x30;
        struct Slot13_021eaf7c *e = (struct Slot13_021eaf7c *)(p + row);
        if (e->flags == 0)
            return 0;
    }

    if (func_ov002_021c1ef0(obj, slot, index) == 0)
        return 0;
    if (*(int *)(gOv002_Battle + 0) == slot &&
        *(int *)(gOv002_Battle + 0x1c) == index)
        return 0;

    if (Ov002_CanChangeControl(slot, index, obj->f0) == 0)
        return 0;
    if (func_ov002_021c1e44(obj, slot, index) == 0)
        return 1;
    return 0;
}
