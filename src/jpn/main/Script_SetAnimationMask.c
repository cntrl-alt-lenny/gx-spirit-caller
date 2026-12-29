#include "../game/script_layers.h"
#include "../game/script_objects.h"

int Script_SetAnimationMask(ScriptSprite *sprite, int index, int on) {
    if (index < 0) {
        sprite->animated.set.mask = on ? ~0u : 0;
    } else if (on) {
        sprite->animated.set.mask |= 1 << index;
    } else {
        sprite->animated.set.mask &= ~(1 << index);
    }
    return 1;
}
