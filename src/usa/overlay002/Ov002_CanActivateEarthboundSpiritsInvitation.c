#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_attack.h"

/* On an opposing attack whose attacker has a second choice: two or more monsters to attack, or
 * one monster and a direct attack in mode 1. */
int Ov002_CanActivateEarthboundSpiritsInvitation(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateOnOpposingAttack(effect, context) != 0) {
        int targets = Ov002_CountAttackTargets(BATTLE.player, BATTLE.slot);
        if (targets >= 2) {
            return 1;
        }
        if (targets != 0 &&
                Ov002_GetDirectAttackEffectMode(BATTLE.player, BATTLE.slot, 1) == 1) {
            return 1;
        }
    }
    return 0;
}
