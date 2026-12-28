/* Ov002_FitsSlotDimensionhole: read the slot's card id up front, require both
 * Ov002_CanTargetSlot and (not) Ov002_IsSlotUnaffectedByEffect, that the slot
 * is on the effect's own side and a monster slot, then report whether the cached id was set. */
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDimensionhole(Ov002Effect *effect, int player, int idx) {
    Ov002Slot *sr = &gOv002_Duel.players[player & 1].slots[idx];
    int id = sr->card.id;
    if (Ov002_CanTargetSlot(effect, player, idx) == 0)
        return 0;
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, idx) != 0)
        return 0;
    if (player != effect->player)
        return 0;
    if (idx >= 5)
        return 0;
    return id != 0;
}
