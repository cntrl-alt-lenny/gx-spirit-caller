#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_monster.h"

int Ov002_FitsSlotDestroyOpposingUpToAttack(Ov002Effect *effect, int player, int idx) {
    if (idx >= 5) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, idx, 1) == 0) {
        return 0;
    }
    return Ov002_GetSlotAttack(player, idx) <= effect->targets[2];
}
