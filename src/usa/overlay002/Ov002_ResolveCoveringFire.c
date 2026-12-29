#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

/* Tries to add the ATK of the targeted monster to that of the attacked one. */
int Ov002_ResolveCoveringFire(Ov002Effect *effect, Ov002Effect *context) {
    int battlePlayer = BATTLE.other;
    int battleSlot = BATTLE.otherSlot;
    int packed, player, slot;

    if (Ov002_RunCanActivateTest(effect, context) == 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        packed = Ov002_GetTargetSlot(effect, 0);
        player = packed & 0xff;
        slot = ((u16)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_TryAddSlotEffect(effect, battlePlayer, battleSlot, effect->id, 4,
                    (u16)Ov002_GetSlotAttack(player, slot));
        }
    }
    return 0;
}
