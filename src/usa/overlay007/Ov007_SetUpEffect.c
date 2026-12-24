#include "../game/ov007_core.h"

/* Puts all 3D objects of an effect in front of the card. look: the size, and the position times
 * 256. */
int Ov007_SetUpEffect(EffectView *view, Script *effect, int look) {
    int i;
    void *object;

    for (i = 0;; i++) {
        object = (void *)func_0202160c(effect, OBJECT_3D, i);
        if (!object) {
            break;
        }
        func_0202165c(object, VALUE_LOOK, look);
        func_0202165c(object, VALUE_X, 0);
        func_0202165c(object, VALUE_Y, 0);
        func_0202165c(object, VALUE_Z, -26);
    }
    return 1;
}
