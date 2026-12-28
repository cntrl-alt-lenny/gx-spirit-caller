#include "../game/script_objects.h"

/* A negative index changes all four lights at once. */
int Script_SetModelLightMask(ScriptModel *model, int index, int on) {
    if (index < 0) {
        model->lightMask = on ? 15 : 0;
    } else if (on) {
        model->lightMask = model->lightMask | (1 << index);
    } else {
        model->lightMask = model->lightMask & ~(1 << index);
    }
    return 1;
}
