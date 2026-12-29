#include "../game/object_model.h"
#include "../game/object3d.h"

int Object3d_SetMaterialLights(Object3d *object, int index, unsigned int flags) {
    ModelMaterial *material;

    if (index < 0) {
        object->useMaterialLights = 0;
    } else {
        material = object->model.materials + index;
        if (material == 0) {
            return 0;
        }
        material->lights[0] = (flags & 1) != 0;
        material->lights[1] = (flags & 2) != 0;
        material->lights[2] = (flags & 4) != 0;
        material->lights[3] = (flags & 8) != 0;
        object->useMaterialLights = 1;
    }
    return 1;
}
