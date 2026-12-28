#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void Ov002_BeginEventGroup(void); /* Opens a group of events. */
extern void Ov002_EndEventGroup(void); /* Closes it. */

/* Tries to destroy the face-up target. If that succeeds, requests damage to both players, the
 * opponent first: the target's ATK for Ring of Destruction, else 1000. */
int Ov002_ResolveDestroyAndDamageBoth(Ov002Effect *effect) {
    int target;
    int player, slot;
    int damage;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &target)) {
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (SLOT(player, slot).card.id != 0 && SLOT(player, slot).faceUp) {
            if (effect->id == RING_OF_DESTRUCTION) {
                damage = Ov002_GetSlotAttack(player, slot);
            } else {
                damage = 1000;
            }
            Ov002_BeginEventGroup();
            if (Ov002_TryDestroyFirstTarget(effect)) {
                Ov002_DealEffectDamage(effect, 1 - effect->player, damage);
                Ov002_DealEffectDamage(effect, effect->player, damage);
            }
            Ov002_EndEventGroup();
            return 0;
        }
    }
    return 0;
}
