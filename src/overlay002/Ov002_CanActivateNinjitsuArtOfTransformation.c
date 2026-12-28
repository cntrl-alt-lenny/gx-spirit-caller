#include "game/ov002_effect.h"

/* Ov002_CanActivateNinjitsuArtOfTransformation: C-39d Ov002_CanSpecialSummon predicate with a
 * 0x868-indexed read —
 * require Ov002_CanSpecialSummon(bit0), then report (cf17c[(bit0&1)] + 021ff2c8(self, bit0))
 * nonzero. */

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);
extern char gOv002_Duel_DeckCount[];

int Ov002_CanActivateNinjitsuArtOfTransformation(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) != 0) {
        return (*(int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868)
                + Ov002_CountHandExceptSource(self, self->player)) != 0;
    }
    return 0;
}
