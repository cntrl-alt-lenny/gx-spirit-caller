#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Ov002Effect;
int Ov002_FitsSlotTheLawOfTheNormal(struct Ov002Effect *unusedEffect, int player, int idx) {
    if (idx >= 5) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].faceUp == 0) {
        return 0;
    }
    if (Ov002_IsNormalMonsterInSlot(player, idx) == 0) {
        return 0;
    }
    if (Ov002_GetSlotLevel(player, idx) <= 2) {
        return 1;
    }
    return 0;
}
