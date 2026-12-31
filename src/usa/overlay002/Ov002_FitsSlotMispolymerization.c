#include "../game/ov002_duel.h"
#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Card_IsFusion(int id);

int Ov002_FitsSlotMispolymerization(Ov002Effect *effect, int player, int idx) {
    unsigned int id;

    if (idx >= 5) {
        return 0;
    }
    id = gOv002_Duel.players[player & 1].slots[idx].card.id;
    if (id == 0) {
        return 0;
    }
    if (Card_IsFusion(id) == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].faceUp == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, idx) == 0;
}
