#include "../game/script_objects.h"

Object3d *Script_GetModelObject(ScriptModel *model) {
    return model->resources.object;
}
