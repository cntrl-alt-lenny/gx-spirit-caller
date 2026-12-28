#include "../game/script_objects.h"

typedef struct Obj Obj;             /* the 3D object, as Object3d_SetModelReleaseFlags calls it */
extern int Object3d_SetModelReleaseFlags(Obj *o);

int Script_FreeModelResources(ScriptModel *model) {
    ScriptModelResources *resources = &model->resources;
    int i;

    if (resources->object != 0) {
        Object3d_SetModelReleaseFlags((Obj *)resources->object);
        resources->object = 0;
    }
    if (resources->file != 0 && !resources->borrowed) {
        Task_Invoke(resources->file);
        resources->file = 0;
    }
    for (i = 0; i < SCRIPT_MODEL_ANIMATION_FILES; i++) {
        if (resources->animationFiles[i] != 0 && !resources->borrowed) {
            Task_Invoke(resources->animationFiles[i]);
            resources->animationFiles[i] = 0;
        }
    }
    for (i = 0; i < SCRIPT_MODEL_MOTIONS; i++) {
        if (model->motions[i].slot >= 0) {
            Script_FreeMotionSlot(model->motions[i].slot);
            model->motions[i].slot = -1;
            model->motions[i].active = 0;
        }
    }
    model->active = 0;
    return 1;
}
