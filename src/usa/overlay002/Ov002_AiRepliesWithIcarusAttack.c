#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(int player);
extern int Ov002_FitsSlotDestroyOpposingCardTarget(Ov002Effect *effect, int player, int targetSlot);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);

int Ov002_AiRepliesWithIcarusAttack(Ov002Effect *effect) {
    if (Ov002_AiCompareBoards(effect->player) < 0) {
        return 0;
    }
    return Ov002_CountSlotsWhere(effect,
                   (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingCardTarget) >= 2;
}
