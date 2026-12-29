#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiUsesHeartOfClearWater(Ov002Effect *effect, Ov002Effect *previous) {
    int target = Ov002_AiPickEquipTarget(effect, effect->player, -1, 0);

    if (target >= 0) {
        if (Ov002_GetSlotAttack(effect->player, target) < 1300) {
            if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
