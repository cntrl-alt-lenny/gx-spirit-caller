#include "../game/ov002_effect_steps.h"

/* Keep the original starting turn if the countdown is already running. */
int Ov002_ResolveFinalCountdown(Ov002Effect *effect) {
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0) {
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 5, (u16)TURN.turnCount);
    }
    return 0;
}
