#include "../game/memory.h"

#include "../game/object3d.h"

void Object3d_Finish(void) {
    Object3d *objects = gObject3dState.objects;

    if (objects == 0) {
        return;
    }
    Memory_FreeBlock(objects);
    gObject3dState.objects = 0;
}
