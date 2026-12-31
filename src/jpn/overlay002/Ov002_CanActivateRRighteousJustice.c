#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

typedef unsigned short u16;
extern int Card_IsElementalHero(int id);
int Ov002_CanActivateRRighteousJustice(Ov002Effect *self) {
    int r = Ov002_CountFaceUpMonstersWhere(self->player, Card_IsElementalHero);
    if (r != 0) {
        if (Ov002_CountFittingSlots(self) >= r) {
            return 2;
        }
    }
    return 0;
}
