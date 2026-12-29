#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

/* Before or at damage calculation, while the opponent attacks a face-up monster of the player. */
int Ov002_CanActivateCoveringFire(Ov002Effect *effect) {
    int player;

    if ((effect->event == EVENT_CALCULATE_DAMAGE || effect->event == EVENT_BEFORE_CALCULATION) &&
            BATTLE.direct == 0) {
        player = effect->player;
        if (BATTLE.player != player && BATTLE.other == player &&
                SLOT(BATTLE.other, BATTLE.otherSlot).card.id != 0) {
            if (SLOT(BATTLE.other, BATTLE.otherSlot).faceUp != 0) {
                return 1;
            }
        }
    }
    return 0;
}
