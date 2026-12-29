#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_activation.h"

/* An opposing attack on a monster of the player's own, unless the previous link has the
 * same card ID, whichever copy it is. */
int Ov002_CanActivateRedirectAttackOnOwnMonster(Ov002Effect *effect, Ov002Effect *previous) {
    int defendingPlayer;
    int defendingSlot;

    if (previous != 0 && previous->id == effect->id) {
        return 0;
    }
    if (effect->event == EVENT_ATTACK) {
        int attackingPlayer = BATTLE.player;
        defendingPlayer = BATTLE.other;
        defendingSlot = BATTLE.otherSlot;
        if (attackingPlayer == 1 - effect->player && defendingPlayer == effect->player &&
                defendingSlot <= LAST_MONSTER_SLOT &&
                SLOT(defendingPlayer, defendingSlot).card.id != 0) {
            return 1;
        }
    }
    return 0;
}
