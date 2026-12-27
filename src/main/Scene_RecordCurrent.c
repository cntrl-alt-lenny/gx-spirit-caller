#include "game/scene.h"

void Scene_RecordCurrent(void) {
    int depth = data_02105904.depth;
    SavedScene *scene;

    scene = &data_02105904.scenes[depth];
    scene->mode = Scene_GetMode();
    scene->result = gSharedState.result;
    scene->choice = gSharedState.choice;
    scene->unk0c = gSharedState.unk044;
}
