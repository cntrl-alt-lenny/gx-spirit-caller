#include "../game/script_objects.h"
#include "../game/script_state.h"

int Script_FreeMotionSlot(int slot) {
    ScriptShared *shared = &gScriptShared;

    if (gScriptShared.items[slot].id < 0) {
        return 0;
    }
    shared->items[slot].id = -1;
    return 1;
}
