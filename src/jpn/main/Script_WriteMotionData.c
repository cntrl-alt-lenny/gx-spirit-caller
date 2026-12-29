#include "../game/script_views.h"
#include "../game/script_state.h"

int Script_WriteMotionData(int slot, int *src, int count) {
    int i;
    ScriptShared *shared = &gScriptShared;

    if (gScriptShared.items[slot].id < 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        shared->items[slot].motionData[i] = src[i];
    }
    return 1;
}
