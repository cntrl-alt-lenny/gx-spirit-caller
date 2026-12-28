#include "../game/ov002_battle.h"

extern char gOv002_Duel_BattlePosition[];

/* An attack on a face-down monster in Defense Position. */
int Ov002_CanActivateAgainstFaceDownDefender(void) {
    int row;
    int slotOffset;

    if (BATTLE.direct != 0) {
        return 0;
    }
    row = PLAYER_OFFSET(BATTLE.other);
    slotOffset = SLOT_OFFSET(BATTLE.otherSlot);
    if (*(u16 *)(gOv002_Duel_SlotActive + row + slotOffset) != 0) {
        return 0;
    }
    return *(u16 *)(gOv002_Duel_BattlePosition + row + slotOffset) != 0;
}
