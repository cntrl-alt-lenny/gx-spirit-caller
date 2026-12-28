/* Object3d_CreateChild: as Object3d_Create, but the textures and palettes of the
 * model are freed: the child borrows those of its parent. */
#include "../game/object3d.h"
#include <nitro/mi.h>

extern void Task_InvokeLocked(void *block);

Object3d *Object3d_CreateChild(Model *model, Object3d *parent) {
    Object3d *object = Object3d_FindFree();

    if (object == 0) {
        return 0;
    }
    if (model == 0) {
        return 0;
    }
    Fill32(0, object, sizeof(Object3d));
    Copy32(model, object, sizeof(Model));
    if (object->model.textures != 0) {
        Task_InvokeLocked(object->model.textures);
        object->model.textures = 0;
    }
    if (object->model.palettes != 0) {
        Task_InvokeLocked(object->model.palettes);
        object->model.palettes = 0;
    }
    object->parent = parent;
    return Object3d_Activate(object);
}
