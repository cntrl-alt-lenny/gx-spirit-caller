#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"

/* Turns the face-down target face up. */
int Ov002_ResolveBookOfTaiyou(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        u16 location = target;
        u8 slot = (int)location >> 8;

        if (SLOT(player, (short)slot).faceUp == 0) {
            if (SLOT(player, (short)slot).battlePosition != 0) {
                Ov002_TryChangePosition(effect, player, slot, 1, 1);
            } else {
                Ov002_FlipCardByEffect(effect, player, slot, 1);
            }
        }
    }
    return 0;
}
