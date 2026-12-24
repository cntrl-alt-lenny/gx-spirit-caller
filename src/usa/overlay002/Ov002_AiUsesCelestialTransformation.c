/* Ov002_AiUsesCelestialTransformation: two independent 2-call guard blocks, self->b0
 * re-read fresh at each call site. */
#include "ov002_core.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountInHand(int bit0, int a);

int Ov002_AiUsesCelestialTransformation(struct Ov002Self *self) {
    if (Ov002_CountFaceUpCardsOf(self->b0, 0x160a) != 0) {
        if (Ov002_CountInHand(self->b0, 0x1620) != 0)
            return 1;
    }
    if (Ov002_CountFaceUpCardsOf(self->b0, 0x190b) != 0) {
        if (Ov002_CountInHand(self->b0, 0x1917) != 0)
            return 1;
    }
    return 0;
}
