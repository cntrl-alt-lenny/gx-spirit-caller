#include "../game/ov002_effect_steps.h"

int Ov002_ResolveChangeAnsweredEffect(int effect, Ov002Effect *previous) {
    u16 *flags = &previous->copyFlags;

    (void)effect;
    *flags |= 0x20;
    return 0;
}
