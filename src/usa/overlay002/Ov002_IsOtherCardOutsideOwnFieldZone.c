#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_stats.h"

int Ov002_IsOtherCardOutsideOwnFieldZone(Ov002Effect *self, int player, int idx)
{
    if (player == self->player && idx == 10) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) {
        return 0;
    }
    return self->copy != gOv002_Duel.players[player & 1].slots[idx].card.player + (gOv002_Duel.players[player & 1].slots[idx].card.index << 1);
}
