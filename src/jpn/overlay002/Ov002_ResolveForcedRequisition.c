#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);

/* Ov002_TriggerForcedRequisition sets flag 5 and clears the counter at the first trigger, then adds
 * one for each further trigger. The other player discards counter + 1 cards, or the whole hand. */
int Ov002_ResolveForcedRequisition(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_QueueSetSlotFlag(effect->player, effect->slot, 5, 0);
        return 0x7f;
    case 0x7f: {
        u32 handCount;
        u32 discards;
        int other = 1 - effect->player;

        handCount = DUEL.players[other & 1].handCount;
        discards = SLOT(effect->player, effect->slot).counter + 1;
        Ov002_RequestDiscard(other, discards < handCount ? discards : handCount, 0, 1);
        return 0;
    }
    default:
        return 0;
    }
}
