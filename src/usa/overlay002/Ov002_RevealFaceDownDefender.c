#include "../game/ov002_battle.h"

extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern void Ov002_QueueWait(int threshold);

/* Shows the face of an attacked face-down card for a moment. The card itself stays face down. */
int Ov002_RevealFaceDownDefender(void) {
    int row = PLAYER_OFFSET(BATTLE.other);
    int offset = SLOT_OFFSET(BATTLE.otherSlot);

    if (*(u16 *)(gOv002_Duel_SlotActive + row + offset) == 0) {
        Ov002_QueueFlipCardDisplay(BATTLE.other, BATTLE.otherSlot, 1);
        Ov002_QueueWait(30);
        Ov002_QueueFlipCardDisplay(BATTLE.other, BATTLE.otherSlot, 0);
    }
    return 1;
}
