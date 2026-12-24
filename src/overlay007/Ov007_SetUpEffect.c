#include "game/ov007_core.h"

/* Puts all 3D objects of an effect in front of the card. look: the size, and the position times
 * 256. */
int Ov007_SetUpEffect(EffectView *view, Script *effect, int look) {
    int i;
    void *object;

    for (i = 0;; i++) {
        object = (void *)func_02021660(effect, OBJECT_3D, i);
        if (!object) {
            break;
        }
        func_020216b0(object, VALUE_LOOK, look);
        func_020216b0(object, VALUE_X, 0);
        func_020216b0(object, VALUE_Y, 0);
        func_020216b0(object, VALUE_Z, -26);
    }
    return 1;
}
