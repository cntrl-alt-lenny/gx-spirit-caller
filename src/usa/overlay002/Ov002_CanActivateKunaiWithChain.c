#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* Returns 2 if the opponent's attacker, in Attack Position, can be targeted: that is enough to
 * activate the card. Returns 1 if a monster to equip must still be found. */
int Ov002_CanActivateKunaiWithChain(Ov002Effect *effect) {
    if (effect->event == EVENT_ATTACK || effect->event == EVENT_REPLY) {
        int attacker = BATTLE.player;
        int slot = BATTLE.slot;

        if (SLOT(attacker, slot).card.id != 0 && SLOT(attacker, slot).battlePosition == 0 &&
                Ov002_CanTargetSlot(effect, attacker, slot) != 0) {
            if (effect->player != attacker) {
                return 2;
            }
        }
    }
    return 1;
}
