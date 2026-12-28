#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_FitsSlotOpposingFaceUpLevelFour(Ov002Effect *effect, int player, int slot) {
    unsigned int id = DUEL.players[player & 1].slots[slot].card.id;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (player != 1 - effect->player) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].active == 0) {
        return 0;
    }
    return Ov002_GetSlotLevel(player, slot) == 4;
}
