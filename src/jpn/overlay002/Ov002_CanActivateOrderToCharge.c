#include "../game/ov002_chain.h"

extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_FitsSlotDestroyOpposingMonsters(Ov002Effect *effect, int player, int slot);

int Ov002_CanActivateOrderToCharge(Ov002Effect *effect) {
    return Ov002_CountSlotsWhere(effect,
                   (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingMonsters) > 0;
}
