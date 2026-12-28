#include "../game/ov002_effect.h"

/* Ov002_CanActivateRRighteousJustice: Pool word is a function ptr. */
typedef unsigned short u16;
extern int Card_IsElementalHero(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int cardId));
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
int Ov002_CanActivateRRighteousJustice(Ov002Effect *self) {
    int r = Ov002_CountFaceUpMonstersWhere(self->player, Card_IsElementalHero);
    if (r != 0) {
        if (Ov002_CountFittingSlots(self) >= r) return 2;
    }
    return 0;
}
