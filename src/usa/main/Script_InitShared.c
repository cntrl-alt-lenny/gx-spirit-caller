#include "../game/script_state.h"

#include "../game/scene2d.h"

ScriptShared gScriptShared = {0};

int Script_InitShared(int limit) {
    ScriptShared *shared = &gScriptShared;
    int i;

    Fill32(0, shared, sizeof(*shared));
    shared->limit = limit;
    shared->seed = (u16)gSharedState.frame;
    for (i = 0; i < SCRIPT_ITEMS; i++) {
        shared->items[i].id = -1;
    }
    return 1;
}
