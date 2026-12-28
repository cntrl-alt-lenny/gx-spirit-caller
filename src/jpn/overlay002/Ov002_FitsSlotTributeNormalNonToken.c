#include "../game/ov002_duel.h"

extern int Card_IsToken(int id);
extern int Ov002_IsNormalMonsterInSlot(int player, int slot);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

struct Self {
    unsigned short f0;
    unsigned short side : 1;
};

int Ov002_FitsSlotTributeNormalNonToken(struct Self *self, int player, int idx) {
    if (Card_IsToken(gOv002_Duel.players[player & 1].slots[idx].card.id) != 0)
        return 0;
    if (Ov002_IsNormalMonsterInSlot(player, idx) == 0)
        return 0;
    if (Ov002_CanTribute(self->side, player, idx) != 0) {
        if (self->side == player || gOv002_Duel.players[player & 1].slots[idx].active != 0)
            return 1;
    }
    return 0;
}
