#include "../game/ov002_effects.h"
#include "../game/ov002_effect.h"

extern Ov002CardRecord gOv002_DuelCardRecords[];

/* Write the packed location if requested and return whether the target is still there. */
int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location) {
    Ov002PackedTarget *target;
    int count;
    u32 slot, player, copy;
    u32 offset, base;
    Ov002Slot *slots;

    if (index < 5) {
        target = &effect->packedTargets[index];
    } else {
        target = &gOv002_ExtraTargets.packed[(effect->targetBase + index - 5) % 128];
    }
    if (location != 0) {
        *location = (u16)((u8)target->player | ((u8)target->slot << 8));
    }
    count = effect->choiceCount > effect->targetCount ? effect->choiceCount : effect->targetCount;
    if (index >= count) {
        return 0;
    }
    slot = target->slot;
    if (slot > FIELD_SLOT) {
        return 0;
    }
    player = target->player;
    offset = PLAYER_OFFSET(player);
    base = offset + (u32)&DUEL;
    if (CURSOR_SLOT(base + SLOT_OFFSET(slot)).card.id == 0) {
        return 0;
    }
    slots = ((Ov002Player *)base)->slots;
    copy = target->copy;
    if (copy != COPY(slots[slot].card)) {
        return 0;
    }
    return target->state == gOv002_DuelCardRecords[copy].count;
}

