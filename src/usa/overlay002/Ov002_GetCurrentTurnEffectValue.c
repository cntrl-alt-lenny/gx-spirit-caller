#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_GetCurrentTurnEffectValue(int player, int slot, int effectId) {
    unsigned short head = CHAIN(PLAYER_OFFSET(player), slot);
    Ov002Node *node = Ov002_FindCurrentTurnEffect(head, effectId, -1);

    return node ? node->value : -1;
}
