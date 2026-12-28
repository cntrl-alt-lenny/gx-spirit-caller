#include "../game/script_state.h"

struct ScriptMotionCommand **Script_GetMotionData(int index, int *startFrame) {
    ScriptShared *shared = &gScriptShared;

    if (gScriptShared.items[index].id < 0) {
        return 0;
    }
    if (startFrame != 0) {
        *startFrame = shared->items[index].id;
    }
    return (struct ScriptMotionCommand **)shared->items[index].unk04;
}
