#include "../game/ov002_battle.h"
#include "../game/ov002_activation.h"

/* The attacked card must be face up in Defense Position. */
int Ov002_CanActivateAgainstFaceUpDefender(void) {
    if (BATTLE.direct != 0) {
        return 0;
    }
    if (SLOT(BATTLE.other, BATTLE.otherSlot).faceUp == 0) {
        return 0;
    }
    return SLOT(BATTLE.other, BATTLE.otherSlot).battlePosition != 0;
}
