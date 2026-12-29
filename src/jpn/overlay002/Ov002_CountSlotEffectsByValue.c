#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CountSlotEffectsByValue(int player, int slot, int effectId, int value) {
    u16 head = CHAIN(PLAYER_OFFSET(player), slot);

    return Ov002_CountEffectNodesByValue(head, effectId, value);
}
