#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);

int Ov002_ResolveRecoverStoredGraveCopy(Ov002Effect *effect) {
    int idx = Ov002_FindInGrave(effect->player, effect->copy);

    if (idx >= 0) {
        Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player, &DUEL.players[effect->player & 1].grave[idx]);
    }
    return 0;
}
