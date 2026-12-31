#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

/* Turns a face-down card in defence position face up in attack position. */
int Ov002_ResolveShadowOfEyes(Ov002Effect *effect) {
    int target;
    int player, slot;

    if (effect->effectNegated) {
        return 0;
    }

    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;

        if (SLOT(player, slot).battlePosition == 0) {
            return 0;
        }
        if (SLOT(player, slot).active != 0) {
            return 0;
        }

        Ov002_TryChangePosition(effect, player, slot, 1, 2);
    }
    return 0;
}
