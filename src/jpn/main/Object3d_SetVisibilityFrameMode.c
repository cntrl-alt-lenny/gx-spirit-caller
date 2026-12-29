#include "../game/object_tracks.h"
#include "../game/object_animation.h"
#include "../game/object3d.h"

int Object3d_SetVisibilityFrameMode(Object3d *o, unsigned int mode, int val, int flag) {
    if (o != 0 && o->visibilityTracks != 0) {
        unsigned int i;
        int j;
        unsigned int count;
        VisibilityTrack *g;
        FrameState *e;

        count = o->visibilityTracks->count;
        for (i = 0; i < count; i++) {
            FrameState *entries = o->visibilityStates;
            g = o->visibilityTracks->tracks[i];
            e = &entries[i];
            e->on = -1;
            if (flag >= 0) {
                e->loop = flag;
            }
            switch (mode) {
            case 0:
                val = 0;
                case 6: {
                    e->pos.index = 0;
                    for (j = 0; j < g->keyCount - 1; j++) {
                        if (g->frames[j + 1] > val) {
                            break;
                        }
                        e->pos.index++;
                    }
                    e->pos.previous = 0;
                    e->pos.tick = val;
                }
            case 5:
                e->forward = 0;
                e->backward = 0;
                e->stepForward = 0;
                e->stepBackward = 0;
                break;
            case 7:
                e->done = 0;
                break;
            case 1:
                e->forward = -1;
                e->backward = 0;
                e->stepBackward = 0;
                break;
            case 2:
                e->backward = -1;
                e->forward = 0;
                e->stepForward = 0;
                break;
            case 3:
                e->stepForward = -1;
                e->backward = 0;
                break;
            case 4:
                e->stepBackward = -1;
                e->forward = 0;
                break;
            }
        }
        return 1;
    }
    return 0;
}
