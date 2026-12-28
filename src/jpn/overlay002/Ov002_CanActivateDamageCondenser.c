/* Ov002_CanActivateDamageCondenser (ov002): only for type6 == 0xf with the +0x14 word's
 * bit 21 equal to the card's side bit: both checks must pass, then report
 * whether that side's deckCount is non-zero. */
#include "../game/ov002_duel.h"

struct Self0220c320 {
    u16 id;
    u16 b0 : 1;
    u16 sub5 : 5;
    u16 type6 : 6;
    u16 pad : 4;
    u16 f4[8];
    unsigned int pad14 : 21;
    unsigned int side14 : 1;
    unsigned int rest14 : 10;
};

extern int Ov002_CanActivateWithDiscardCost(struct Self0220c320 *effect, struct Ov002Effect *arg1);
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);

int Ov002_CanActivateDamageCondenser(struct Self0220c320 *self, void *arg1) {
    if (self->type6 == 0xf) {
        if (self->side14 != self->b0)
            return 0;
        if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg1) == 0)
            return 0;
        if (Ov002_CanActivateWithDiscardCost(self, arg1) == 0)
            return 0;
        return gOv002_Duel.players[self->b0 & 1].deckCount != 0;
    }
    return 0;
}
