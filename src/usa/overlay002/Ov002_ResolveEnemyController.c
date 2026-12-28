#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter,
        u16 value);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern void Ov002_RequestChangeControl(int player, int slot);

/* targets[2] is the chosen effect: 1 changes the target's position, 2 takes control of it. */
int Ov002_ResolveEnemyController(Ov002Effect *effect) {
    int target, player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
        goto end;
    }

    target = Ov002_GetTargetSlot(effect, 0);
    player = (u8)target;
    slot = (u8)((u16)target >> 8);

    if (Ov002_EffectStillFitsSlot(effect, player, slot) == 0) {
        goto end;
    }

    switch (effect->targets[2]) {
    case 1:
        Ov002_TryChangePosition(effect, player, slot, 0, 1);
        return 0;
    case 2:
        Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 1, effect->player);
        if (player == effect->player) {
            goto controlled;
        }
        if (Ov002_IsUnaffectedBySpell(player, slot, player != effect->player) == 0) {
            if (Ov002_CanChangeControl(player, slot, effect->id) != 0) {
                Ov002_RequestChangeControl(player, slot);
            }
        }
controlled:
        return 0;
    default:
        goto end;
    }
end:
    return 0;
}
