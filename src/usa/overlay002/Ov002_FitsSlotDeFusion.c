#include "game/ov002_areas.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"

extern int Card_IsFusion(int id);

int Ov002_FitsSlotDeFusion(Ov002Effect *self, int player, int slot) {
    int id = gOv002_Duel.players[player & 1].slots[slot].card.id;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[slot].faceUp == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(self, player, slot) == 0) {
        return 0;
    }
    return Card_IsFusion(id) != 0;
}
