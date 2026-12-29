#include "../game/ov002_battle.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_slot_stats.h"

int Ov002_CanActivateAgainstHighDefence(void) {
    if (Ov002_CanActivateAgainstFaceUpDefender() == 0) {
        return 0;
    }
    return Ov002_GetSlotDefense(BATTLE.other, BATTLE.otherSlot) >= 2000;
}
