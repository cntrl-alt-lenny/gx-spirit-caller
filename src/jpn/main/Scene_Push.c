#include "../game/scene.h"

/* Saves the current scene mode, to return to it later, with result and choice as they are now. */
void Scene_Push(void) {
    u32 base = (u32)&gSave.sceneStack;    /* held as a number: the original register order */
    u32 depth = ((SceneStack *)base)->depth;
    SavedScene *scene;

    ((SceneStack *)base)->depth = depth + 1;
    scene = (SavedScene *)(depth * sizeof(SavedScene) + base);
    ((SavedScene *)(depth * sizeof(SavedScene) + base))->mode = Scene_GetMode();
    scene->result = gSharedState.result;
    scene->choice = gSharedState.choice;
    scene->unk0c = gSharedState.unk044;
}
