#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);

/* Clears the player effect that Parasite Paracide recorded for this copy; its node stays in the
 * chain. */
int Ov002_StartParasiteParacide(Ov002Effect *effect) {
    Ov002_QueueUpdateEffectNodeToClear(effect->player, PLAYER_EFFECTS, PARASITE_PARACIDE,
            effect->copy);
    return 1;
}
