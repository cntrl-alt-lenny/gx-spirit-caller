#include "../game/script_objects.h"

extern void Task_InvokeLocked(void *block);
extern void Task_Invoke(void *block);

int Script_UnloadAnimatedSprite(ScriptSprite *sprite) {
    ScriptCellSet *set = &sprite->animated.set;
    u8 *motionFlags;
    int i;

    for (i = 0; i < SCRIPT_SPRITE_CELLS; i++) {
        if (set->cellAnimations[i] != 0) {
            Task_InvokeLocked(set->cellAnimations[i]);
            set->cellAnimations[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (set->loaded[i] != 0) {
            Task_Invoke(set->loaded[i]);
            set->loaded[i] = 0;
        }
    }
    motionFlags = &sprite->motion.flags;    /* taken before the test, as the original does */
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
