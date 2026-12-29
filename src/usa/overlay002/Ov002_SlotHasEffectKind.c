#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind) {
    unsigned short head = CHAIN(PLAYER_OFFSET(player), slot);

    return Ov002_FindEffectNodeByKind(head, effectId, kind) != 0;
}
