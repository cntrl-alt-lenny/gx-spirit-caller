#include "../game/ov002_ai.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiUsesWildNaturesRelease(Ov002Effect *effect) {
    int i;

    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (Ov002_EffectFitsSlot(effect, effect->player, i) != 0 &&
                (unsigned)AI_STATE.attackScores[i] > 1) {
            if (Ov002_GetSlotDefense(effect->player, i) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
