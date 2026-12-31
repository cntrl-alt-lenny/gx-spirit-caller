#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsToken(int id);

int Ov002_FitsSlotTributeNormalNonToken(Ov002Effect *self, int player, int idx) {
    if (Card_IsToken(gOv002_Duel.players[player & 1].slots[idx].card.id) != 0) {
        return 0;
    }
    if (Ov002_IsNormalMonsterInSlot(player, idx) == 0) {
        return 0;
    }
    if (Ov002_CanTribute(self->player, player, idx) != 0) {
        if (self->player == player || gOv002_Duel.players[player & 1].slots[idx].active != 0) {
            return 1;
        }
    }
    return 0;
}
