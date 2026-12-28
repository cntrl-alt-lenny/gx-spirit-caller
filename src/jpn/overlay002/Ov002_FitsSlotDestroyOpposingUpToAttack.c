#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotAttack(int player, int idx);

int Ov002_FitsSlotDestroyOpposingUpToAttack(Ov002Effect *effect, int player, int idx) {
    if (idx >= 5)
        return 0;
    if (player == effect->player)
        return 0;
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0)
        return 0;
    if (func_ov002_021c1fa4(effect, player, idx, 1) == 0)
        return 0;
    return Ov002_GetSlotAttack(player, idx) <= effect->targets[2];
}
