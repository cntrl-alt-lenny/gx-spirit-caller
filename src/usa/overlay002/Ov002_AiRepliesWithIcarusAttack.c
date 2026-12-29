#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_target_slot.h"

int Ov002_AiRepliesWithIcarusAttack(Ov002Effect *effect) {
    if (Ov002_AiCompareBoards(effect->player) < 0) {
        return 0;
    }
    return Ov002_CountSlotsWhere(effect,
                   (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingCardTarget) >= 2;
}
