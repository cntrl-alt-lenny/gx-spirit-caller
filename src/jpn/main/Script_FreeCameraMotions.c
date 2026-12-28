#include "../game/script_objects.h"

extern int Script_FreeMotionSlot(int index);

int Script_FreeCameraMotions(ScriptCamera *o) {
    int i;
    unsigned char *fp = &o->motions[0].flags;

    for (i = 0; i < 3; i++, fp += 16) {
        if (o->motions[i].slot >= 0) {
            Script_FreeMotionSlot(o->motions[i].slot);
            o->motions[i].slot = -1;
            *fp &= ~1;
        }
    }
    o->active = 0;
    return 1;
}
