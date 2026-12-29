#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon.h"

/* targets[2] is the chosen effect: 1 changes the target's position, 2 takes control of it. */
int Ov002_ResolveEnemyController(Ov002Effect *effect) {
    int target, player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = (u8)target;
        slot = (u8)((u16)target >> 8);

        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            switch (effect->targets[2]) {
            case 1:
                Ov002_TryChangePosition(effect, player, slot, 0, 1);
                return 0;
            case 2:
                Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 1, effect->player);
                if (player != effect->player &&
                        Ov002_IsUnaffectedBySpell(player, slot, player != effect->player) == 0 &&
                        Ov002_CanChangeControl(player, slot, effect->id) != 0) {
                    Ov002_RequestChangeControl(player, slot);
                }
                return 0;
            default:
                break;
            }
        }
    }
    return 0;
}
