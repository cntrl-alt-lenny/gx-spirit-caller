#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Self0221429c {
    u16 _f0;
    u16 player : 1;
    u16 idx : 5;
    u16 kind : 6;
    u16 _rest : 4;
    u16 _f4a : 2;
    u16 skip : 1;
};

extern int Ov002_GetSlotAttack(int player, int idx);
extern int Ov002_DestroySlots(void *self, int mask);
extern int Ov002_DealEffectDamage(void *card, int side, int amount);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov002_ResolveJigenBakudan(struct Self0221429c *self) {
    int i;
    int sum;
    Ov002Slot *slot;

    if (self->skip) {
        return 0;
    }
    if (self->kind == 2) {
        sum = 0;
        for (i = 0; i < 5; i++) {
            slot = data_ov002_022cf08c.players[self->player & 1].slots;
            if (slot[i].card.id != 0) {
                sum += Ov002_GetSlotAttack(self->player, i);
            }
        }
        Ov002_DestroySlots(self, 0x1f << (self->player << 4));
        Ov002_DealEffectDamage(self, 1 - self->player, (sum + 1) >> 1);
    } else {
        Ov002_QueueSetSlotFlag(self->player, self->idx, 5, 1);
    }
    return 0;
}
