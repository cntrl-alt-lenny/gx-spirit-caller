#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);

int Ov002_ResolveRecoverSelfFromGrave(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int index = Ov002_FindInGrave(effect->player, effect->copy);

    if (index >= 0) {
        Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player,
                &DUEL.players[effect->player & 1].grave[index]);
    }
    return 0;
}
