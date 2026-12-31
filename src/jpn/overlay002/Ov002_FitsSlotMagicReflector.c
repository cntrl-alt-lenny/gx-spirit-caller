#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
int Ov002_FitsSlotMagicReflector(Ov002Effect *self, int player, int idx) {
    unsigned int id = gOv002_Duel.players[player & 1].slots[idx].card.id;
    if (id == 0) {
        return 0;
    }
    if (player != self->player) {
        return 0;
    }
    if (idx < 5 || idx > 10) {
        return 0;
    }
    if ((gOv002_Duel.players[player & 1].slots[idx].flags >> 9 & 1) == 0) {
        if (Card_GetType(id) == 23) {
            return 0;
        }
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    {
        if (gOv002_Duel.players[player & 1].slots[idx].card.index * 2 + gOv002_Duel.players[player & 1].slots[idx].card.player == self->copy) {
            return 0;
        }
    }
    return Ov002_CanTargetSlot(self, player, idx) != 0;
}
