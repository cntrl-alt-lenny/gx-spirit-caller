#include "../game/script_objects.h"

/* A mesh is busy while its texture or palette loads; a model while its textures wait to be uploaded. */
int Script_IsModelBusy(ScriptModel *model) {
    if (model->isMesh) {
        return model->loading;
    }
    if (model->resources.object != 0) {
        return model->resources.object->uploading;
    }
    return 0;
}
