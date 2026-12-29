#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_queue.h"

/* Shows the face of an attacked face-down card for a moment. The card itself stays face down. */
int Ov002_RevealFaceDownDefender(void) {

    if (gOv002_Duel.players[BATTLE.other & 1].slots[BATTLE.otherSlot].faceUp == 0) {
        Ov002_QueueFlipCardDisplay(BATTLE.other, BATTLE.otherSlot, 1);
        Ov002_QueueWait(30);
        Ov002_QueueFlipCardDisplay(BATTLE.other, BATTLE.otherSlot, 0);
    }
    return 1;
}
