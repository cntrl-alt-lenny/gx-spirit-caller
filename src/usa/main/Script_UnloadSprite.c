#include "../game/script_objects.h"

extern void Memory_FreeBlock(void *block);

int Script_UnloadSprite(ScriptSprite *sprite) {
    u8 *motionFlags = &sprite->motion.flags;    /* taken before the test, as the original does */

    if (sprite->motion.slot >= 0) {
        Script_FreeMotionSlot(sprite->motion.slot);
        sprite->motion.slot = -1;
        *motionFlags &= ~1;                 /* active */
    }
    if (sprite->paletteBuffer != 0) {
        Memory_FreeBlock(sprite->paletteBuffer);
        sprite->paletteBuffer = 0;
    }
    sprite->active = 0;
    return 1;
}
