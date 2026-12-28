#include "../game/script_objects.h"

extern void Task_InvokeLocked(void *block);

int Script_UnloadSprite(ScriptSprite *sprite) {
    u8 *motionFlags = &sprite->motion.flags;    /* taken before the test, as the original does */

    if (sprite->motion.slot >= 0) {
        Script_FreeMotionSlot(sprite->motion.slot);
        sprite->motion.slot = -1;
        *motionFlags &= ~1;                 /* active */
    }
    if (sprite->paletteBuffer != 0) {
        Task_InvokeLocked(sprite->paletteBuffer);
        sprite->paletteBuffer = 0;
    }
    sprite->active = 0;
    return 1;
}
