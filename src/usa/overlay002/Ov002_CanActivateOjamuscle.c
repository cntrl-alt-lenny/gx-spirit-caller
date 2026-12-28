#include "../game/ov002_chain.h"

extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_FitsSlotFaceUpMonsterForMassDestruction(Ov002Effect *effect, int player, int slot);

int Ov002_CanActivateOjamuscle(Ov002Effect *effect) {
    return Ov002_CountSlotsWhere(effect,
                   (Ov002SlotTest)Ov002_FitsSlotFaceUpMonsterForMassDestruction) >= 2;
}
