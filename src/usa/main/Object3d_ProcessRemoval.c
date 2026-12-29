#include <nitro/mi.h>

#include "../game/object3d.h"

extern int Object3d_ReleaseTextures(Object3d *arg);
extern int TextureVram_CancelObjectUploads(struct Object3d *key);

void Object3d_ProcessRemoval(Object3d *object) {
    object->removalFrames += 1;
    if (object->removalFrames <= 2) {
        return;
    }

    Object3d_ReleaseTextures(object);
    TextureVram_CancelObjectUploads(object);

    if (object->free) {
        object->free(object->freeArgument);
    }

    Fill32(0, object, sizeof(*object));
}
