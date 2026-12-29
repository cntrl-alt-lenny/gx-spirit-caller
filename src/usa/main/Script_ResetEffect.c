#include "../game/script_views.h"
#include <nitro/mi.h>

#include "../game/script_objects.h"

int Script_ResetEffect(ScriptEffect *o) {
    ScriptObjectState saved;
    int i;
    unsigned char *fp;

    saved = o->state;
    Fill32(0, o, 0xec);
    o->state = saved;
    o->active = 1;
    fp = &o->motions[0].flags;
    for (i = 0; i < 4; i++) {
        o->motions[i].slot = -1;
        *fp &= ~1;
        fp += 16;
    }
    return 1;
}
