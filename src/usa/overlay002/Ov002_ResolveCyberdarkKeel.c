#include "../game/ov002_effect.h"

/* Ov002_ResolveCyberdarkKeel: tag6 + if-else 2 helpers. */
extern int Ov002_ResolveEquipGraveMonsterWithLink13(Ov002Effect *effect);
extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveCyberdarkKeel(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 6) {
        return Ov002_ResolveEquipGraveMonsterWithLink13(self);
    }
    return Ov002_ResolveLifePointChanges(self, arg);
}
