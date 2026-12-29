#include "../game/ov002_effect.h"
#include "../game/ov002_resolve.h"
#include "../game/ov002_resolve_summon.h"

int Ov002_ResolveCyberdarkKeel(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 6) {
        return Ov002_ResolveEquipGraveMonsterWithCaptureLink(self);
    }
    return Ov002_ResolveLifePointChanges(self, arg);
}
