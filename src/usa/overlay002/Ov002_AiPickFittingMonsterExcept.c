#include "../game/ov002_ai.h"

extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_AiPickMaskedMonsterByStats(int player, u32 mask, int attackOrder,
        int defenceOrder);

int Ov002_AiPickFittingMonsterExcept(Ov002Effect *effect, int player, int attackOrder, int defenceOrder,
        int skipSlot) {
    u32 mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    u32 bit = 1;

    /* Callers pass -1 when there is no slot to exclude. Keep the original shift. */
    mask &= ~(bit << (skipSlot + (player << 4)));
    AI_STATE.player = player;
    return Ov002_AiPickMaskedMonsterByStats(player, mask, attackOrder, defenceOrder);
}
