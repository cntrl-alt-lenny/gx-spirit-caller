#include "../game/scene.h"

/* Writes the current scene above the top of the stack, without pushing it. */
void Scene_RecordCurrent(void) {
    SceneStack *stack = &gSave.sceneStack;
    int depth = stack->depth;
    SavedScene *scene;

    scene = &stack->scenes[depth];
    scene->mode = Scene_GetMode();
    scene->result = gSharedState.result;
    scene->choice = gSharedState.choice;
    scene->unk0c = gSharedState.unk044;
}
