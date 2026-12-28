#include "../game/ov002_effect_steps.h"

extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern int Ov002_ResolveEquipTarget(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Turns a face-up attack-position target to defence, then equips the card to it. */
int Ov002_ResolveDShield(Ov002Effect *effect, Ov002Effect *context) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!effect->effectNegated && Ov002_IsTargetStillThere(effect, 0, 0)) {
            int target = Ov002_GetTargetSlot(effect, 0);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);

            if (SLOT(player, slot).faceUp != 0 && SLOT(player, slot).battlePosition == 0)
                Ov002_TryChangePosition(effect, player, slot, 0, 1);
        }
        return 0x7f;
    case 0x7f:
        return Ov002_ResolveEquipTarget(effect, context);
    default:
        return 0;
    }
}
