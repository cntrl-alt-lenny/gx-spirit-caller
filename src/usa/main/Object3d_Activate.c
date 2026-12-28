#include "../game/object3d.h"
#include <nitro/mi.h>

extern int Object3d_PrepareTextures(Object3d *object);
extern void Object3d_DrawNode(Object3d *object, int nodeIndex);
extern int Object3d_FreeResources(Object3d *object);

Object3d *Object3d_Activate(Object3d *object) {
    int i;

    object->textureSkipMask = gObject3dState.textureSkipMask;
    object->paletteSkipMask = gObject3dState.paletteSkipMask;
    if (object->model.textures != 0 && Object3d_PrepareTextures(object) == 0) {
        Fill32(0, object, sizeof(Object3d));
        return 0;
    }
    object->used = 1;
    object->ready = 1;
    object->scaleX = SCALE_ONE;
    object->scaleY = SCALE_ONE;
    object->scaleZ = SCALE_ONE;
    object->draw = Object3d_DrawNode;
    object->free = Object3d_FreeResources;
    object->freeArgument = object;
    for (i = 0; i < OVERRIDE_COUNT; i++) {
        object->textureOverrides[i].index = -1;
    }
    for (i = 0; i < OVERRIDE_COUNT; i++) {
        object->paletteOverrides[i].index = -1;
    }
    object->nodeMask = -1;
    object->materialMask = -1;
    object->alphaScaleMask = -1;
    object->zeroAlphaMask = 0;
    object->autoPolygonId = 1;
    return object;
}
