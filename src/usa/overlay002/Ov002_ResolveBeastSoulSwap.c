#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Node794 {
    u16 f0;      /* +0x0 */
    u16 b0 : 1;  /* +0x2 */
    char _pad[8];
    u16 fc;      /* +0xc */
};

extern int Ov002_IsTargetStillThere(void *self, int a, int b);
extern int func_ov002_02257564(int a, int b, int c);
extern int Ov002_ReturnSlotToHand(int a, int b, int c);
extern int Ov002_FindInHand(int a, int b);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021ff37c(void *self, int arg1);
extern void Ov002_AiPickTarget(int a, u16 b, void *c);
extern int func_ov002_022106c4(int a, int b, int c);
extern void func_ov002_02259204(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);

int Ov002_ResolveBeastSoulSwap(struct Node794 *self, int arg1) {
    int bit, field;

    switch (CE288->f_5a8) {
    case 0x80:
        if (Ov002_IsTargetStillThere(self, 0, 0) == 0)
            goto case80_fail;

        {
            int v = Ov002_GetTargetSlot((struct node *)self, 0);
            bit = (u8)v;
            field = (u8)((u16)v >> 8);
        }

        if (func_ov002_02257564((int)self, bit, field) == 0)
            goto case80_fail;

        {
            Ov002CardWord *slot = &data_ov002_022cf08c.players[bit & 1].slots[field].card;
            CE288->f_5ac = slot->index * 2 + slot->player;
        }

        Ov002_ReturnSlotToHand((int)self, bit, field);
        return 0x7f;

    case80_fail:
        return 0;

    case 0x7f: {
        int r = Ov002_FindInHand(self->b0, CE288->f_5ac);
        if (r < 0)
            return 0;
        self->fc = (u16)Card_GetLevel(data_ov002_022cf08c.records[CE288->f_5ac].id);
        if (func_ov002_021ff37c(self, arg1) != 0)
            return 0x7d;
        return 0;
    }

    case 0x7d:
        if (data_ov002_022cd664[self->b0] == 1) {
            Ov002_AiPickTarget(self->b0, self->f0, (void *)func_ov002_022106c4);
        } else {
            func_ov002_021ae320(self->b0, 0x11e);
            func_ov002_02259204((int)func_ov002_022106c4);
        }
        return 0x7c;

    case 0x7c:
        if (Ov002_IsTargetPicked() == 0)
            return 0x7d;
        func_ov002_0227acc8(self->b0,
            &data_ov002_022cf08c.players[self->b0 & 1].hand[data_ov002_022cf08c.selectedIndex],
            1, self->f0 << 16);
        return 0;

    case 0x7e:
    default:
        return 0;
    }
}
