#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CountSlotEffects(int player, int slot, int effectId) {
    unsigned short head = CHAIN(PLAYER_OFFSET(player), slot);

    return Ov002_CountEffectNodes(head, effectId);
}
