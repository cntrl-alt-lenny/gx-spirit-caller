#include "game/card_ids.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"

int Ov002_ResolveSendMarkedMonstersToGrave(Ov002Effect *effect) {
    Ov002Slot *source;
    int i, side, slot;

    if (effect->effectNegated) {
        return 0;
    }
    source = &DUEL.players[effect->player & 1].slots[effect->slot];
    if (effect->copy != source->card.index * 2 + source->card.player) {
        return 0;
    }
    i = 0;
    do {
        side = DUEL.turnPlayer ^ i;
        slot = 0;
        do {
            if (Ov002_SlotHasEffect(side, slot, MONSTER_REBORN)) {
                Ov002_SendSlotToGrave(effect, side, slot);
            }
            slot++;
        } while (slot < 5);
        i++;
    } while (i < 2);
    return 0;
}
