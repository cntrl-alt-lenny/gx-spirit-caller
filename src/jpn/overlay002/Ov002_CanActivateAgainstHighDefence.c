#include "../game/ov002_battle.h"

extern int Ov002_CanActivateAgainstFaceUpDefender(void);
extern int Ov002_GetSlotDefense(int player, int slot);

int Ov002_CanActivateAgainstHighDefence(void) {
    if (Ov002_CanActivateAgainstFaceUpDefender() == 0) {
        return 0;
    }
    return Ov002_GetSlotDefense(BATTLE.other, BATTLE.otherSlot) >= 2000;
}
