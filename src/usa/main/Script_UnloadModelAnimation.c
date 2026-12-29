#include "../game/script_objects.h"

extern int Object3d_FreeNodeAnimation(void *block);
extern int Object3d_FreeMatrixTracks(MatrixTracks *tracks);
extern void Memory_Free(void *block);

/* Takes the node and matrix animations (flags: ANIMATE_*) off the 3D object. Then it frees the file
 * of the slot, but not the model's own archive (slot -1) or a file of another model. */
int Script_UnloadModelAnimation(ScriptModel *model, int slot, u32 flags) {
    ScriptModelResources *resources = &model->resources;
    slot = (signed char)slot;
    void *file;

    if (resources->borrowed) {
        ScriptModel *source = Script_FindObject(Script_GetCurrent(), OBJECT_3D, resources->source);

        /* the pointer starts at slot 0, so slot -1 is resources.file */
        file = (source->resources.slotFiles + 1)[slot];
    } else if (slot >= 0) {
        file = resources->animationFiles[slot];
    } else {
        file = resources->file;
    }
    if (file == 0) {
        return 1;
    }
    if ((flags & ANIMATE_NODES) && resources->object->nodeAnimation != 0) {
        Object3d_FreeNodeAnimation(resources->object->nodeAnimation);
        resources->object->nodeAnimation = 0;
    }
    if ((flags & ANIMATE_MATRICES) && resources->object->matrixTracks != 0) {
        Object3d_FreeMatrixTracks(resources->object->matrixTracks);
        resources->object->matrixTracks = 0;
    }
    if (!resources->borrowed && slot >= 0 && resources->animationFiles[slot] != 0) {
        Memory_Free(resources->animationFiles[slot]);
        resources->animationFiles[slot] = 0;
    }
    return 1;
}
