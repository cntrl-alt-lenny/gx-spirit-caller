#include "../game/scene.h"

/* Take the mode from the saved current scene and the results from its caller.
 * Return through scenes which cannot resume directly. */
int Scene_ResumeSaved(void) {
    int depth = data_02105824.depth;
    SavedScene *caller;
    int mode;

    if (depth == 0) {
        return 0;
    }
    caller = &data_02105824.scenes[depth - 1];
    gSharedState.result = caller->result;
    gSharedState.choice = caller->choice;
    gSharedState.unk044 = caller->unk0c;
    gSharedState.mode = caller[1].mode - 1;

    /* Test the saved mode before popping another caller. */
    goto checkMode;
restoreCaller:
    gSharedState.mode = Scene_Pop() - 1;
    gSharedState.result = 0;
    gSharedState.choice = 0;
checkMode:
    mode = gSharedState.mode + 1;
    if (mode == 22 || mode == 54 || mode == 46 || mode == 56 || mode == 38) {
        goto restoreCaller;
    }
    return (mode >= 4) ? 1 : 0;
}
