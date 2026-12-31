/* Ov002_FitsSlotEarthquake: is this an active card in a monster slot whose value is not set and which
 * Ov002_IsSlotUnaffectedByEffect does not rule out? */
#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotEarthquake(Ov002Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[slot].active == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[slot].value != 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
