#include "../game/ov002_effect_steps.h"

extern int Ov002_FindLastInGraveById(int player, int cardId);
extern int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);

int Ov002_ResolveRecoverPolymerization(Ov002Effect *effect) {
    int index = Ov002_FindLastInGraveById(effect->player, 0x12e5);

    if (index >= 0) {
        Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player,
                &DUEL.players[effect->player & 1].grave[index]);
    }
    return 0;
}
