#include "../game/script_views.h"
#include "../game/script_objects.h"

int Script_GetCameraVectors(ScriptCamera *src, ScriptVec *o1, ScriptVec *o2,
    ScriptVec *o3) {
    if (o1 != 0) {
        *o1 = src->eye;
    }
    if (o2 != 0) {
        *o2 = src->target;
    }
    if (o3 != 0) {
        *o3 = src->up;
    }
    return 1;
}
