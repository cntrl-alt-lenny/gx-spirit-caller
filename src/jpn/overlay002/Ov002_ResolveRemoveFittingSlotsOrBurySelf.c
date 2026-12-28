#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveSendActiveSelfToGrave(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags);
extern unsigned int Ov002_CountSetBits(unsigned int bits);

/* targetIndex keeps the number of cards removed. */
int Ov002_ResolveRemoveFittingSlotsOrBurySelf(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 1) {
        return Ov002_ResolveSendActiveSelfToGrave(effect, previous);
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = Ov002_CountSetBits(
                Ov002_RemoveSlotsFromPlay(effect, Ov002_GetFittingSlots(effect), 2));
        return 0x7f;
    case 0x7f: {
        Ov002CardWord *card = &DUEL.players[effect->player & 1].slots[effect->slot].card;

        if (effect->copy != card->index * 2 + card->player) {
            return 0;
        }
        if (DUEL.players[effect->player & 1].slots[effect->slot].active == 0) {
            return 0;
        }
        Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3,
                (u16)(EFFECTS.targetIndex * 300));
        return 0;
    }
    }
    return 0;
}
