#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* Keep the original starting turn if the countdown is already running. */
int Ov002_ResolveFinalCountdown(Ov002Effect *effect) {
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0) {
        Ov002_AddPlayerEffect(effect->player, effect->id, 5, (u16)TURN.turnCount);
    }
    return 0;
}
