#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

/* Before or at damage calculation, while the opponent attacks a face-up monster of the player. */
int Ov002_CanActivateCoveringFire(Ov002Effect *effect) {
    int player;

    if (effect->event != EVENT_CALCULATE_DAMAGE && effect->event != EVENT_BEFORE_CALCULATION) {
        goto cannotActivate;
    }
    if (BATTLE.direct != 0) {
        goto cannotActivate;
    }
    player = effect->player;
    if (BATTLE.player == player) {
        goto cannotActivate;
    }
    if (BATTLE.other != player) {
        goto cannotActivate;
    }
    if (SLOT(BATTLE.other, BATTLE.otherSlot).card.id == 0) {
        goto cannotActivate;
    }
    if (SLOT(BATTLE.other, BATTLE.otherSlot).faceUp != 0) {
        return 1;
    }
cannotActivate:
    return 0;
}
