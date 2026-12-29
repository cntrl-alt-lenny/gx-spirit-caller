/* Object3d_Create: allocate a record (Object3d_FindFree), zero it, copy the
 * model to its start, then hand it to Object3d_Activate. Null/alloc-fail -> return 0. */
#include "../game/object_model.h"
#include "../game/object3d.h"
#include <nitro/mi.h>

Object3d *Object3d_Create(Model *model) {
    Object3d *object = Object3d_FindFree();

    if (object == 0) {
        return 0;
    }
    if (model == 0) {
        return 0;
    }
    Fill32(0, object, sizeof(Object3d));
    Copy32(model, object, sizeof(Model));
    return Object3d_Activate(object);
}
