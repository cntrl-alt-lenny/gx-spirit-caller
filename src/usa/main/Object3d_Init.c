#include "../game/object_model.h"
#include "../game/object3d.h"
#include <nitro/mi.h>

/* Makes room for a number of objects. Object3d_Finish frees it. */
void Object3d_Init(int count) {
    Object3dState *state = &gObject3dState;
    int size = count * sizeof(Object3d);
    void *objects;

    state->count = count;
    objects = Memory_AllocForGroup(size, 4, 0);
    state->objects = objects;
    Fill32(0, objects, state->count * sizeof(Object3d));
    Fill32(0, &gScriptCameraMatrix, sizeof(gScriptCameraMatrix));
    Object3d_InitFade();

    state->firstPolygonId = 0;
    state->polygonIdCount = 64;
    state->usedPolygonIds = 0;
    state->textureSkipMask = 0;
    state->paletteSkipMask = 0;
}
