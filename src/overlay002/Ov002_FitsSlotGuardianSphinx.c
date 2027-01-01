#include "game/ov002_duel.h"
#include "game/ov002_effect.h"

/* An opposing monster that is not immune to the effect. */
int Ov002_FitsSlotGuardianSphinx(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *target;
    if (player == effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    target = &gOv002_Duel.players[player & 1].slots[slot];
    return target->card.id != 0;
}
