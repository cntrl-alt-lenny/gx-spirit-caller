#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int func_ov002_021d7c1c(Ov002Effect *self, int player, void *card);

int Ov002_ResolveRecoverStoredGraveCopy(Ov002Effect *effect) {
    int idx = Ov002_FindInGrave(effect->player, effect->copy);

    if (idx >= 0) {
        func_ov002_021d7c1c(effect, effect->player, &DUEL.players[effect->player & 1].grave[idx]);
    }
    return 0;
}
