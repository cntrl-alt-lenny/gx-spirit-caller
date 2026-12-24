#include "../game/ov002_duel.h"

typedef struct {
    char _pad0[2];
    unsigned short b0 : 1;
    unsigned short _rest2 : 15;
    char _pad1[2];
    unsigned short f_6 : 8;
    unsigned short _rest6 : 8;
    char _pad2[4];
    unsigned short f_c;
} Ov002Self_0228b204;

extern int Ov002_GetTargetSlot(Ov002Self_0228b204 *self, int idx);
extern int func_ov002_021b38e4(int player, int idx, int zero);
extern int Card_IsUnion(int id);
extern int func_ov002_021ff2cc(Ov002Self_0228b204 *self, Ov002Self_0228b204 *arg1);
extern int Ov002_EffectFitsSlot(Ov002Self_0228b204 *self, int player, int idx);
extern int Ov002_FindFreeSpellZone(int player);

int Ov002_AiRepliesWithFormationUnion(Ov002Self_0228b204 *self, Ov002Self_0228b204 *arg1) {
    int idx;
    int id;

    if (!arg1) {
        return 0;
    }
    if (arg1->b0 == self->b0) {
        return 0;
    }

    if (arg1->f_6 != 1) {
        goto end0;
    }
    {
        int r;
        unsigned char t;

        t = (unsigned char)(((unsigned short)Ov002_GetTargetSlot(arg1, 0)) >> 8);
        if (t > 10) {
            goto end0;
        }

        r = Ov002_GetTargetSlot(arg1, 0);
        idx = (unsigned char)(((unsigned short)r) >> 8);
        if ((r & 0xff) != self->b0) {
            return 0;
        }

        r = func_ov002_021b38e4(self->b0, idx, 0);
        if (r != 0xffff) {
            if ((r & 0xff) == self->b0) {
                idx = (unsigned char)(((unsigned short)r) >> 8);
            }
        }
    }

    id = data_ov002_022cf08c.players[self->b0 & 1].slots[idx].card.id;

    if (!Card_IsUnion(id)) {
        goto end0;
    }

    if (idx >= 5) {
        self->f_c = 2;
        if (!func_ov002_021ff2cc(self, arg1)) {
            goto end0;
        }
        if (!Ov002_EffectFitsSlot(self, self->b0, idx)) {
            goto end0;
        }
        return 1;
    } else {
        self->f_c = 1;
        if (Ov002_FindFreeSpellZone(self->b0) < 0) {
            goto end0;
        }
        if (Ov002_EffectFitsSlot(self, self->b0, idx) != 0) {
            return 1;
        }
    }

end0:
    return 0;
}
