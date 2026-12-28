#include "../game/ov002_chain.h"

extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov002_ResolveJigenBakudan(Ov002Effect *effect) {
    int i;
    int sum;
    Ov002Slot *slots;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->event == 2) {
        sum = 0;
        for (i = 0; i < 5; i++) {
            slots = DUEL.players[effect->player & 1].slots;
            if (slots[i].card.id != 0) {
                sum += Ov002_GetSlotAttack(effect->player, i);
            }
        }
        Ov002_DestroySlots(effect, 0x1f << (effect->player << 4));
        Ov002_DealEffectDamage(effect,1 - effect->player, (sum + 1) >> 1);
    } else {
        Ov002_QueueSetSlotFlag(effect->player, effect->slot, 5, 1);
    }
    return 0;
}
