#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_activation.h"

/* When the opponent attacks one of the player's face-up monsters in defence position. The value of the
 * effect must not be 0. */
int Ov002_CanActivateOnAttackOfFaceUpDefender(Ov002Effect *effect, Ov002Effect *unusedContext) {
    u32 player;

    if (effect->event != EVENT_ATTACK) {
        return 0;
    }
    if (effect->value == 0) {
        return 0;
    }
    player = effect->player;
    if (BATTLE.player != 1 - player) {
        return 0;
    }
    if (BATTLE.other != player) {
        return 0;
    }
    if (BATTLE.direct != 0) {
        return 0;
    }
    if (SLOT(BATTLE.other, BATTLE.otherSlot).faceUp == 0) {
        return 0;
    }
    return SLOT(BATTLE.other, BATTLE.otherSlot).battlePosition != 0;
}
