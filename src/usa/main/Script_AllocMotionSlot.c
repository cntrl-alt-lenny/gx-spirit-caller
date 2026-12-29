#include "../game/script_views.h"
#include "../game/script_state.h"

int Script_AllocMotionSlot(int startFrame) {
    ScriptShared *shared = &gScriptShared;
    int i = 1;

    while (i < SCRIPT_ITEMS) {
        if (shared->items[i].id < 0) {
            break;
        }
        i++;
    }
    if (i >= SCRIPT_ITEMS) {
        return -1;
    }
    shared->items[i].id = startFrame;
    return i;
}
