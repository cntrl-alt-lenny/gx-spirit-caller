#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_SlotHasCurrentTurnEffectValue(int player, int slot, int effectId, int value) {
    unsigned short head = CHAIN(PLAYER_OFFSET(player), slot);

    return Ov002_FindCurrentTurnEffect(head, effectId, value) != 0;
}
