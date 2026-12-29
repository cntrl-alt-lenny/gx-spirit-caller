#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

/* effect->choiceCount counts the choices so far: two different own slots, then an opposing one. */
int Ov002_FitsTwoOwnThenOpponent(Ov002Effect *effect, int player, int slot) {
    if (Ov002_EffectFitsSlot(effect, player, slot) == 0) {
        return 0;
    }
    switch (effect->choiceCount) {
    case 2:
        return effect->player != player;
    case 1:
        if (Ov002_GetTargetSlot(effect, 0) == (u16)((u8)player | ((u16)(u8)slot << 8))) {
            return 0;
        }
        /* fallthrough */
    case 0:
        if (player == effect->player) {
            return 1;
        }
        break;
    }
    return 0;
}
