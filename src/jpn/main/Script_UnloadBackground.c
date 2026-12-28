#include "../game/script_objects.h"

extern int Script_UpdateBackgroundPlanes(void *background);
extern void Task_InvokeLocked(void *block);

int Script_UnloadBackground(ScriptBackground *background) {
    int slot;

    background->visible = 0;
    Script_UpdateBackgroundPlanes(background);
    slot = background->motion.slot;
    if (slot >= 0) {
        Script_FreeMotionSlot(slot);
        background->motion.slot = -1;
        background->motion.active = 0;
    }
    if (background->paletteBuffer) {
        Task_InvokeLocked(background->paletteBuffer);
        background->paletteBuffer = 0;
    }
    background->active = 0;
    return 1;
}
