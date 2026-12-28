#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"

extern int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Only on the player's own turn, on an attack or a reply, with the source card in the battle;
 * then another card in the hand must qualify. */
int Ov002_CanActivateOwnBattleWithHandCost(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event == EVENT_ATTACK || effect->event == EVENT_REPLY) {
        if (TURN.turnPlayer != effect->player) {
            return 0;
        }
        if (!(gOv002_Battle.player == effect->player && gOv002_Battle.slot == effect->slot) &&
                !(gOv002_Battle.other == effect->player &&
                        gOv002_Battle.otherSlot == effect->slot)) {
            return 0;
        }
        return Ov002_CanActivateWithListableOtherHandCard(effect, context);
    }
    return 0;
}
