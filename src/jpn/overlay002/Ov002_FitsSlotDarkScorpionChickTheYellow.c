/* Ov002_FitsSlotDarkScorpionChickTheYellow: card.id guard, require Ov002_CanTargetSlot, then report
 * whether Ov002_IsSlotUnaffectedByEffect is clear (sibling of Ov002_FitsSlotMonsterTarget w/o the
 * idx guard). */
#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotDarkScorpionChickTheYellow(Ov002Effect *effect, int player, int idx) {
    Ov002Slot *sr = &gOv002_Duel.players[player & 1].slots[idx];
    if (sr->card.id == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, idx) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, idx) == 0;
}
