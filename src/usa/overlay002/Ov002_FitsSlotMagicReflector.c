#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 b0:1; u16 pad:15; u16 low:6; u16 value:9; u16 high:1; };

extern unsigned int Card_GetType(int id);
extern int Ov002_CanTargetSlot(struct Self *card, int side, int slot);
int Ov002_FitsSlotMagicReflector(struct Self *self, int player, int idx) {
    unsigned int id = gOv002_Duel.players[player & 1].slots[idx].card.id;
    if (id == 0) return 0;
    if (player != self->b0) return 0;
    if (idx < 5 || idx > 10) return 0;
    if ((gOv002_Duel.players[player & 1].slots[idx].flags >> 9 & 1) == 0) {
        if (Card_GetType(id) == 23) return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) return 0;
    {
        if (gOv002_Duel.players[player & 1].slots[idx].card.index * 2 + gOv002_Duel.players[player & 1].slots[idx].card.player == self->value) return 0;
    }
    return Ov002_CanTargetSlot(self, player, idx) != 0;
}
