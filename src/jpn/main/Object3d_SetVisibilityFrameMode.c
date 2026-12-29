#include "../game/object_animation.h"
#include "../game/object3d.h"

typedef struct {
    unsigned int on : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, flag : 1, b6 : 1, rest : 25;
    signed int index : 10;
    unsigned int middle : 10, value : 10, rest2 : 2;
} Entry;

int Object3d_SetVisibilityFrameMode(Object3d *o, unsigned int mode, int val, int flag) {
    if (o != 0 && o->visibilityTracks != 0) {
        unsigned int i;
        int j;
        unsigned int count;
        VisibilityTrack *g;
        Entry *e;

        count = o->visibilityTracks->count;
        for (i = 0; i < count; i++) {
            Entry *entries = o->visibilityStates;
            g = o->visibilityTracks->tracks[i];
            e = &entries[i];
            e->on = 1;
            if (flag >= 0) {
                e->flag = flag;
            }
            switch (mode) {
            case 0:
                val = 0;
                case 6: {
                    e->index = 0;
                    for (j = 0; j < g->keyCount - 1; j++) {
                        if (g->frames[j + 1] > val) {
                            break;
                        }
                        e->index++;
                    }
                    e->middle = 0;
                    e->value = val;
                }
            case 5:
                e->b1 = 0;
                e->b2 = 0;
                e->b3 = 0;
                e->b4 = 0;
                break;
            case 7:
                e->b6 = 0;
                break;
            case 1:
                e->b1 = 1;
                e->b2 = 0;
                e->b4 = 0;
                break;
            case 2:
                e->b2 = 1;
                e->b1 = 0;
                e->b3 = 0;
                break;
            case 3:
                e->b3 = 1;
                e->b2 = 0;
                break;
            case 4:
                e->b4 = 1;
                e->b1 = 0;
                break;
            }
        }
        return 1;
    }
    return 0;
}
