#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_GetSlotEffectValueByKind(int player, int slot, int effectId, int kind) {
    unsigned short head = CHAIN(PLAYER_OFFSET(player), slot);
    Ov002Node *node = Ov002_FindEffectNodeByKind(head, effectId, kind);

    return node ? node->value : -1;
}
