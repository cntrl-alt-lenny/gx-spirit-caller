#include "../game/script_objects.h"

/* A mesh has only its motions to free. A model from an archive also frees the files that it has not
 * borrowed, and marks its 3D object for removal, which happens some frames later. */
int Script_ReleaseModel(ScriptModel *model) {
    if (model->state.pc == 0) {
        return 0;
    }
    if (model->isMesh) {
        Script_FreeModelMotions(model);
    } else {
        Script_FreeModelResources(model);
    }
    model->state.pc = 0;
    return 1;
}
