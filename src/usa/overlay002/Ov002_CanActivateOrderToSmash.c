#include "../game/ov002_chain.h"
#include "../game/ov002_target_slot.h"

int Ov002_CanActivateOrderToSmash(Ov002Effect *effect) {
    return Ov002_CountSlotsWhere(effect,
                   (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingSpellTrapTarget) > 0;
}
