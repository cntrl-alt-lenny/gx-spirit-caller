#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Ov002_GetSlotAttack(int player, int slot);

int Ov002_FitsSlotWidespreadRuin(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[slot].faceUp == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[slot].battlePosition != 0) {
        return 0;
    }
    if (effect->statStored != 0) {
        return effect->targets[0] == Ov002_GetSlotAttack(player, slot);
    }
    return 1;
}
