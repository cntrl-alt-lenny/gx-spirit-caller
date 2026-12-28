#include "../game/scene.h"

/* Writes the current scene above the top of the stack, without pushing it. */
void Scene_RecordCurrent(void) {
    int depth = gSave_SceneStack.depth;
    SavedScene *scene;

    scene = &gSave_SceneStack.scenes[depth];
    scene->mode = Scene_GetMode();
    scene->result = gSharedState.result;
    scene->choice = gSharedState.choice;
    scene->unk0c = gSharedState.unk044;
}
