#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueChangeCappedCounters(int player, int slot, int change);

int Ov002_ResolveAddOneSelfCounter(Ov002Effect *effect) {
    int player = effect->player;
    int slot = effect->slot;
    Ov002CardWord *card = &SLOT(player, slot).card;

    if (effect->copy != COPY_AT(card)) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    Ov002_QueueChangeCappedCounters(player, slot, 1);
    return 0;
}
