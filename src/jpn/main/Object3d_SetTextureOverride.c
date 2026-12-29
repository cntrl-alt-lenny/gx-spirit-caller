#include "../game/object_model.h"
#include "../game/object3d.h"

/* Records another texture, already at this address in video memory, to draw in place of the one
 * with this index. Object3d_ApplyMaterial ignores it for a child that uses its parent's textures,
 * and a running texture animation brings its own address. Returns 0 when all entries are taken by
 * other indices. */
int Object3d_SetTextureOverride(Object3d *object, int index, int address, ModelTexture *texture) {
    int i;
    ModelTexture *entry;

    for (i = 0; i < OVERRIDE_COUNT; i++) {
        if (object->textureOverrides[i].index < 0 || index == object->textureOverrides[i].index) {
            break;
        }
    }
    if (i == OVERRIDE_COUNT) {
        return 0;
    }
    entry = &object->textureOverrides[i].texture;
    *entry = *texture;
    entry->address = address;
    object->textureOverrides[i].index = index;
    return 1;
}
