#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_slot_stats.h"

/* Test opposing slots using the preferred tribute's ATK as the limit. */
int Ov002_AiRepliesWithBurstBreath(Ov002Effect *effect) {
    int mask;
    int tribute;                    /* player in the low byte, slot in the high byte */

    mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    tribute = Ov002_AiPickPreferredTributeFromMask(effect->player, 0, mask);
    if (tribute < 0) {
        return 0;
    }
    effect->testStage = 1;
    effect->targets[0] = Ov002_GetSlotAttack((u8)tribute, (u8)((u16)tribute >> 8));
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > 0;
}
