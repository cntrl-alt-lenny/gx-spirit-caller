#include "../game/object_tracks.h"
#include "../game/object_animation.h"
#include "../game/object3d.h"

int Object3d_SetColourAnimationMode(Object3d *o, unsigned int mode, int val, int flag) {
    if (o != 0 && o->colourTracks != 0) {
        unsigned int i;
        unsigned int count = o->colourTracks->count;

        for (i = 0; i < count; i++) {
            ColourState *entries = o->colourStates;
            int j;
            ColourState *e = &entries[i];

            e->flags.on = -1;
            if (flag >= 0) {
                e->flags.loop = flag;
            }
            switch (mode) {
            case 0:
                val = 0;
                case 6: {
                    for (j = 0; j < COLOUR_CURVES; j++) {
                        ColourCurve *c = o->colourTracks->tracks[i]->curves[j];
                        int height = c->duration;
                        int width = c->count;

                        if (height > 0 && val < height * width) {
                            e->values[j].frame = val;
                            e->values[j].index = val / height;
                        } else {
                            e->values[j].frame = 0;
                            e->values[j].index = 0;
                        }
                    }
                }
            case 5:
                e->flags.forward = 0;
                e->flags.backward = 0;
                e->flags.stepForward = 0;
                e->flags.stepBackward = 0;
                break;
            case 7:
                e->flags.done = 0;
                break;
            case 1:
                e->flags.forward = -1;
                e->flags.backward = 0;
                e->flags.stepBackward = 0;
                break;
            case 2:
                e->flags.backward = -1;
                e->flags.forward = 0;
                e->flags.stepForward = 0;
                break;
            case 3:
                e->flags.stepForward = -1;
                e->flags.backward = 0;
                break;
            case 4:
                e->flags.stepBackward = -1;
                e->flags.forward = 0;
                break;
            }
        }
        return 1;
    }
    return 0;
}
