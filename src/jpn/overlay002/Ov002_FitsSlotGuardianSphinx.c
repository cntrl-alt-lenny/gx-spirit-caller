/* Ov002_FitsSlotGuardianSphinx: opponent + idx guards, reject if Ov002_IsSlotUnaffectedByEffect
 * holds, else report whether the slot's card.id is set. */
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotGuardianSphinx(Ov002Effect *effect, int player, int idx) {
    Ov002Slot *sr;
    if (player == effect->player)
        return 0;
    if (idx >= 5)
        return 0;
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, idx) != 0)
        return 0;
    sr = &gOv002_Duel.players[player & 1].slots[idx];
    return sr->card.id != 0;
}
