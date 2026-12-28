#include "../game/scene.h"

/* Restores the result and choice saved by the last Scene_Push and returns the mode saved with them,
 * or -1 if none is saved. */
int Scene_Pop(void) {
    SceneStack *stack = &gSave_SceneStack;
    int depth = stack->depth;
    SavedScene *scene;

    if (depth == 0) {
        return -1;
    }
    --depth;
    scene = &stack->scenes[depth];
    gSharedState.result = scene->result;
    gSharedState.choice = scene->choice;
    gSharedState.unk044 = scene->unk0c;
    stack->depth = depth;
    return scene->mode;
}
