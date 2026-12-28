#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern int Ov002_CanEffectDestroySlot(Ov002Effect *card, int side, int slot, int check);

int Ov002_FitsSlotDestroyOpposingAttackTarget(Ov002Effect *effect, int player, int idx) {
    if (idx >= 5)
        return 0;
    if (player == effect->player)
        return 0;
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0)
        return 0;
    if (gOv002_Duel.players[player & 1].slots[idx].value != 0)
        return 0;
    if (Ov002_CanTargetSlot(effect, player, idx) == 0)
        return 0;
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, idx) != 0)
        return 0;
    return Ov002_CanEffectDestroySlot(effect, player, idx, 1) != 0;
}
