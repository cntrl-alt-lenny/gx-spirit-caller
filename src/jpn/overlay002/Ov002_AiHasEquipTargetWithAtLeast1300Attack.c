#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiHasEquipTargetWithAtLeast1300Attack(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int slot = Ov002_AiPickEquipTarget(effect, effect->player, -1, 0);

    if (slot >= 0) {
        if (Ov002_GetSlotAttack(effect->player, slot) >= 1300) {
            return 1;
        }
    }
    return 0;
}
