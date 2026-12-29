#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_GetSlotEffectValue(int player, int slot, int effectId) {
    unsigned short head = CHAIN(PLAYER_OFFSET(player), slot);
    Ov002Node *node = Ov002_FindEffectNode(head, effectId);

    return node ? node->value : -1;
}
