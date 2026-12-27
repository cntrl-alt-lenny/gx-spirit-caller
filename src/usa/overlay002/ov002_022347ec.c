#include "../game/ov002_effect_steps.h"

int func_ov002_022347ec(int effect, Ov002Effect *previous) {
    u16 *flags = &previous->copyFlags;

    (void)effect;
    *flags |= 0x20;
    return 0;
}
