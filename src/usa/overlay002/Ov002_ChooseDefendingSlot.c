/* Ov002_ChooseDefendingSlot: sibling of 022446ec (different helper). */
#include "../game/ov002_effect.h"

#include "../game/ov002_battle.h"

int Ov002_ChooseDefendingSlot(Ov002Effect *arg) {
    Ov002_AddTarget(arg, gOv002_Battle.other, gOv002_Battle.otherSlot);
    return 1;
}
