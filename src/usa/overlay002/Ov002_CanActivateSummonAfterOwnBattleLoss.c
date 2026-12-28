#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanSpecialSummon(int player);

/* For this player's monster destroyed in battle and sent to the grave. With an empty deck the
 * card's list must also offer something. */
int Ov002_CanActivateSummonAfterOwnBattleLoss(Ov002Effect *effect) {
    DestructionEvent *details = (DestructionEvent *)&effect->value;

    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        if (Ov002_CountListableCards(effect->player, effect->id,
                Ov002_GetCardListArgument(effect)) == 0) {
            return 0;
        }
    }
    if (effect->event == EVENT_DESTROYED && details->controller == effect->player &&
            details->slot <= LAST_MONSTER_SLOT && details->unk16 &&
            details->destination == GRAVE) {
        return 1;
    }
    return 0;
}
