#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Node794 {
    u16 f0;      /* +0x0 */
    u16 b0 : 1;  /* +0x2 */
    char _pad[8];
    u16 fc;      /* +0xc */
};

extern int Ov002_IsTargetStillThere(void *self, int idx, int out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_ReturnSlotToHand(int a, int b, int c);
extern int Ov002_FindInHand(int a, int b);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanActivateSummonFromHandList(void *effect, int context);
extern void Ov002_AiPickTarget(int player, u16 policy, void *filter);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void func_ov002_02259204(int filter);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);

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

        if (Ov002_EffectStillFitsSlot((int)self, bit, field) == 0)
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
        if (Ov002_CanActivateSummonFromHandList(self, arg1) != 0)
            return 0x7d;
        return 0;
    }

    case 0x7d:
        if (data_ov002_022cd664[self->b0] == 1) {
            Ov002_AiPickTarget(self->b0, self->f0, (void *)Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(self->b0, MSG_SUMMON_FROM_HAND);
            func_ov002_02259204((int)Ov002_GetOwnListableHandAction);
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
