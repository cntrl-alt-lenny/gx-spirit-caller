#include <nitro/mi.h>

#include "../game/object3d.h"

Object3d *Object3d_FindFree(void) {
    int i = 0;
    Object3d *object;
    int count = gObject3dState.count;
    Object3d *objects;

    if (count > 0) {
        objects = gObject3dState.objects;
        object = objects;
        do {
            if (object->used == 0) {
                Fill32(0, &objects[i], sizeof(*object));
                return &gObject3dState.objects[i];
            }
            i++;
            object++;
        } while (i < count);
    }
    return 0;
}
