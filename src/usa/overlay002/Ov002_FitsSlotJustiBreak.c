#include "../game/ov002_effect_steps.h"

extern int Ov002_IsNormalMonsterInSlot(int player, int slot);

/* Every monster the effect can destroy, except face-up Normal Monsters in attack position. */
int Ov002_FitsSlotJustiBreak(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, slot, 0) != 0) {
        if (DUEL.players[player & 1].slots[slot].faceUp == 0 ||
                DUEL.players[player & 1].slots[slot].battlePosition != 0 ||
                Ov002_IsNormalMonsterInSlot(player, slot) == 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}
