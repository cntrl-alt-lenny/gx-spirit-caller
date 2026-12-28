#include "../game/ov002_chain.h"

extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_FitsSlotDestroyOpposingSpellTrapTarget(Ov002Effect *effect, int player, int slot);

int Ov002_CanActivateOrderToSmash(Ov002Effect *effect) {
    return Ov002_CountSlotsWhere(effect,
                   (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingSpellTrapTarget) > 0;
}
