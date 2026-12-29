#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiShouldEquipOpposingMonster(Ov002Effect *effect) {
    int target;

    if (Ov002_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    target = Ov002_AiPickEquipTarget(effect, 1 - effect->player, -1, 0);
    if (target >= 0 && Ov002_GetSlotAttack(1 - effect->player, target) >= 1300) {
        return 1;
    }
    return 0;
}
