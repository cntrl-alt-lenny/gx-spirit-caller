#include "game/ov002_effect.h"
#include "game/ov002_resolve.h"
#include "game/ov002_resolve_summon.h"

int Ov002_ResolveSilentMagicianLV4(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == EVENT_CARD_DRAWN) {
        return Ov002_ResolveAddOneSelfCounter(self);
    }
    return Ov002_ResolveSummonNamedListChoice(self, arg);
}
