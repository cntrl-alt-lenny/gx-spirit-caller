#include "../game/ov002_effect_steps.h"

int Ov002_ResolveGain300AttackPerRemovedCard(Ov002Effect *effect) {
    int side = effect->player;
    int slot = effect->slot;
    Ov002Slot *entry = &DUEL.players[side & 1].slots[slot];
    if (effect->copy != COPY(entry->card)) {
        return 0;
    }
    if (DUEL.players[side & 1].slots[slot].faceUp != 0) {
        Ov002_QueueAddSlotEffect(side, slot, effect->id, 0x12, (u16)(effect->targets[0] * 300));
    }
    return 0;
}
