#include "../game/script_views.h"
#include "../game/script_objects.h"

int Script_FreeEffectMotions(ScriptEffect *o) {
    int i;
    unsigned char *fp = &o->motions[0].flags;

    for (i = 0; i < 4; i++, fp += 16) {
        if (o->motions[i].slot >= 0) {
            Script_FreeMotionSlot(o->motions[i].slot);
            o->motions[i].slot = -1;
            *fp &= ~1;
        }
    }
    o->active = 0;
    return 1;
}
