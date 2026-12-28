#include "../game/ov002_effect_steps.h"

extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueSetFieldSpell(int cardId);

/* Remove the opposing Field Spell, then link face-up monsters to the new source. */
int Ov002_ResolveReplaceFieldSpell(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int side, slot;
    Ov002Player *owner = &DUEL.players[effect->player & 1];
    int other = 1 - effect->player;
    unsigned int opposingFieldId = SLOT(other, FIELD_SLOT).card.id;
    Ov002CardWord *sourceCard = &owner->slots[effect->slot].card;

    if (effect->copy != COPY_AT(sourceCard)) {
        return 0;
    }
    if (opposingFieldId && SLOT(other, FIELD_SLOT).faceUp) {
        Ov002_DestroySlotByCardId(other, FIELD_SLOT, 0, 0);
    }
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (SLOT(side, slot).card.id && SLOT(side, slot).faceUp) {
                unsigned char sourcePlayer = effect->player;
                unsigned char sourceSlot = effect->slot;
                Ov002_QueueAddSlotEffect(side, slot, (u16)(sourcePlayer | (sourceSlot << 8)), 9, 0);
            }
        }
    }
    if (effect->id != opposingFieldId) {
        Ov002_QueueSetFieldSpell(effect->id);
    }
    return 0;
}
