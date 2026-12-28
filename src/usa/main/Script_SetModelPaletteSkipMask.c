#include "../game/script_objects.h"

/* A negative index changes all bits at once. */
int Script_SetModelPaletteSkipMask(ScriptModel *model, int index, int on) {
    if (index < 0) {
        model->paletteSkipMask = on ? (u32)-1 : 0u;
    } else if (on) {
        model->paletteSkipMask = model->paletteSkipMask | (1u << index);
    } else {
        model->paletteSkipMask = model->paletteSkipMask & ~(1u << index);
    }
    return 1;
}
