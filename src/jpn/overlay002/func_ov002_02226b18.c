#include "../game/ov002_duel.h"

struct Ov002Self {
    unsigned short f0;
    unsigned short b0:1;
    unsigned short idx:5;
    unsigned short pad2:10;
    unsigned short pad4:6;
    unsigned short field9:9;
    unsigned short top:1;
    unsigned short pad6[3];
    unsigned short state;
};

extern int func_ov002_021b3538(int player, int idx);
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
extern int func_ov002_02226178(void *self, int a1);
int func_ov002_02226b18(struct Ov002Self *self, int arg) {
    int player, idx, result;
    Ov002CardWord *slot;
    if (self->state == 2) {
        player = self->b0;
        idx = self->idx;
        slot = &data_ov002_022cf08c.players[player & 1].slots[idx].card;
        if (self->field9 != slot->index * 2 + slot->player)
            return 0;
        result = func_ov002_021b3538(player, idx);
        Ov002_TryChangePosition(self, result & 0xff, (((unsigned short)result) >> 8) & 0xff, 0, 0);
        return 0;
    }
    return func_ov002_02226178(self, arg);
}
