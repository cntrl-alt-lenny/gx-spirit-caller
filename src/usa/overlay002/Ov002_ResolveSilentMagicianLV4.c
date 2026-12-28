#include "../game/ov002_effect.h"

/* Ov002_ResolveSilentMagicianLV4: tag6 + if-else 2 helpers. */
extern int Ov002_ResolveAddOneSelfCounter(Ov002Effect *effect);
extern int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveSilentMagicianLV4(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 0x19) {
        return Ov002_ResolveAddOneSelfCounter(self);
    }
    return Ov002_ResolveSummonNamedListChoice(self, arg);
}
