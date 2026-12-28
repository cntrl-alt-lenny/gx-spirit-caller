#include "../game/script_objects.h"

/* A negative index changes all bits at once. */
int Script_SetModelTextureSkipMask(ScriptModel *model, int index, int on) {
    if (index < 0) {
        model->textureSkipMask = on ? (u32)-1 : 0u;
    } else if (on) {
        model->textureSkipMask = model->textureSkipMask | (1u << index);
    } else {
        model->textureSkipMask = model->textureSkipMask & ~(1u << index);
    }
    return 1;
}
