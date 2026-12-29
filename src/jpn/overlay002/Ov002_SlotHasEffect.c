#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_SlotHasEffect(int player, int slot, int effectId) {
    u16 head = CHAIN(PLAYER_OFFSET(player), slot);
    return Ov002_FindEffectNode(head, effectId) != 0;
}
