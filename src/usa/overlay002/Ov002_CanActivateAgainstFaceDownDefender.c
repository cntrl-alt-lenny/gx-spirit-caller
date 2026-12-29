#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_activation.h"

extern char gOv002_Duel_BattlePosition[];

/* An attack on a face-down monster in Defense Position. */
int Ov002_CanActivateAgainstFaceDownDefender(void) {

    if (BATTLE.direct != 0) {
        return 0;
    }
    if (gOv002_Duel.players[BATTLE.other & 1].slots[BATTLE.otherSlot].faceUp != 0) {
        return 0;
    }
    return gOv002_Duel.players[BATTLE.other & 1].slots[BATTLE.otherSlot].battlePosition != 0;
}
