#include "../game/script_motion.h"
#include "../game/script_state.h"

ScriptMotionCommand **Script_GetMotionData(int index, int *startFrame) {
    ScriptShared *shared = &gScriptShared;

    if (gScriptShared.items[index].id < 0) {
        return 0;
    }
    if (startFrame != 0) {
        *startFrame = shared->items[index].id;
    }
    return &shared->items[index].command;
}
