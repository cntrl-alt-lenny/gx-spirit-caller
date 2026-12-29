/* A negative index changes all bits at once. */
#include "../game/object_model.h"
#include "../game/object3d.h"

int Object3d_SetMaterialEnableMask(Object3d *object, int bit, int enabled) {
    if (bit < 0) {
        object->materialMask = enabled ? (unsigned int)-1 : 0u;
    } else if (enabled) {
        object->materialMask = object->materialMask | (1u << bit);
    } else {
        object->materialMask = object->materialMask & ~(1u << bit);
    }
    return 1;
}
