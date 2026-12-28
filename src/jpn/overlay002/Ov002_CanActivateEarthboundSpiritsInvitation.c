#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanActivateOnOpposingAttack(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountAttackTargets(int a, int b);
extern int Ov002_GetDirectAttackEffectMode(int player, int slot, int includeOwn);

/* On an opposing attack whose attacker has a second choice: two or more monsters to attack, or
 * one monster and a direct attack in mode 1. */
int Ov002_CanActivateEarthboundSpiritsInvitation(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateOnOpposingAttack(effect, context) == 0) {
        goto no;
    }
    {
        int targets = Ov002_CountAttackTargets(BATTLE.player, BATTLE.slot);
        if (targets >= 2) {
            return 1;
        }
        if (targets == 0) {
            goto no;
        }
        if (Ov002_GetDirectAttackEffectMode(BATTLE.player, BATTLE.slot, 1) == 1) {
            return 1;
        }
    }
no:
    return 0;
}
