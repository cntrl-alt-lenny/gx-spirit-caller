#include "../game/scene.h"

/* Takes the mode from the saved current scene and the results from its caller, going further
 * back past modes which cannot resume directly. For each of those result and choice become 0.
 * Returns 1 from mode 4 on. */
int Scene_ResumeSaved(void) {
    SceneStack *stack = &gSave.sceneStack;
    int depth = stack->depth;
    SavedScene *caller;
    int mode;

    if (depth == 0) {
        return 0;
    }
    caller = &stack->scenes[depth - 1];
    gSharedState.result = caller->result;
    gSharedState.choice = caller->choice;
    gSharedState.unk044 = caller->unk0c;
    gSharedState.mode = caller[1].mode - 1;

    while ((mode = gSharedState.mode + 1) == 22 || mode == 54 || mode == 46 || mode == 56 ||
        mode == 38) {
        gSharedState.mode = Scene_Pop() - 1;
        gSharedState.result = 0;
        gSharedState.choice = 0;
    }
    return (mode >= 4) ? 1 : 0;
}
