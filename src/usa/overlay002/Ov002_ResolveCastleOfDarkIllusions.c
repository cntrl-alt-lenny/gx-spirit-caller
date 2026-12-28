#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov002_ResolveCastleOfDarkIllusions(Ov002Effect *effect) {
    int side, slot;
    Ov002CardWord *card;
    if (effect->effectNegated) {
        return 0;
    }
    card = &DUEL.players[effect->player & 1].slots[effect->slot].card;
    if (effect->copy != COPY_AT(card)) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].slots[effect->slot].faceUp == 0) {
        return 0;
    }
    Ov002_QueueSetSlotFlag(effect->player, effect->slot, 5, 1);
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (DUEL.players[side & 1].slots[slot].card.id &&
                    DUEL.players[side & 1].slots[slot].faceUp != 0 &&
                Ov002_GetSlotType(side, slot) == 2) {
                unsigned char sourcePlayer = effect->player;
                unsigned char sourceSlot = effect->slot;
                Ov002_QueueAddSlotEffect(side, slot, (u16)(sourcePlayer | (sourceSlot << 8)), 7, 0);
            }
        }
    }
    return 0;
}
