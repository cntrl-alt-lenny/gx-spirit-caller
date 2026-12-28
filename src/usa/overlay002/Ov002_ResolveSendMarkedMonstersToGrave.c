#include "../game/ov002_effect_steps.h"

extern int Ov002_SendSlotToGrave(Ov002Effect *effect, int player, int slot);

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
            if (Ov002_SlotHasEffect(side, slot, 0x12ea)) {
                Ov002_SendSlotToGrave(effect, side, slot);
            }
            slot++;
        } while (slot < 5);
        i++;
    } while (i < 2);
    return 0;
}
