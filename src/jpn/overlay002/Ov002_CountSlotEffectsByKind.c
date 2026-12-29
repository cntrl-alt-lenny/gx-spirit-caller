#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CountSlotEffectsByKind(int player, int slot, int effectId, int kind) {
    u16 head = CHAIN(PLAYER_OFFSET(player), slot);

    return Ov002_CountEffectNodesByKind(head, effectId, kind);
}
