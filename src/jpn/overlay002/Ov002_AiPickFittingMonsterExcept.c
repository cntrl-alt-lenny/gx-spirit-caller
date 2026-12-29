#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prediction.h"

int Ov002_AiPickFittingMonsterExcept(Ov002Effect *effect, int player, int attackOrder, int defenceOrder,
        int skipSlot) {
    u32 mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    u32 bit = 1;

    /* Callers pass -1 when there is no slot to exclude. Keep the original shift. */
    mask &= ~(bit << (skipSlot + (player << 4)));
    AI_STATE.player = player;
    return Ov002_AiPickMaskedMonsterByStats(player, mask, attackOrder, defenceOrder);
}
