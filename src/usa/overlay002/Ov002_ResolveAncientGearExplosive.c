#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"

extern int Card_GetAttack(int id);

/* Destroys the target and deals half of its printed ATK to the opponent. */
int Ov002_ResolveAncientGearExplosive(Ov002Effect *effect) {
    int packed, player, slot, amount;

    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        packed = Ov002_GetTargetSlot(effect, 0);
        player = packed & 0xff;
        slot = ((int)(u16)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            amount = Card_GetAttack(SLOT(player, slot).card.id) / 2;
            Ov002_BeginEventGroup();
            if (Ov002_TryDestroyFirstTarget(effect) != 0) {
                Ov002_DealEffectDamage(effect, 1 - effect->player, amount);
            }
            Ov002_EndEventGroup();
            return 0;
        }
    }
    return 0;
}
