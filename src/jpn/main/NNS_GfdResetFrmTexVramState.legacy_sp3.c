#include "../game/texture_vram.h"
#include "../game/texture_region.h"

extern unsigned short gGfdTexVramSlotCount;

void NNS_GfdResetFrmTexVramState(void) {
    int count;
    int i;
    TextureRegion *s;

    count = gGfdTexVramSlotCount;
    s = &gGfdFrmTexVramRegions;
    if ((unsigned int)count > 1) {
        count++;
    }
    for (i = 0; i < 5; i++) {
        if (i < count) {
            s->enabled = 1;
        } else {
            s->enabled = 0;
        }
        if (s->useHalfSize != 0) {
            s->start = 0;
            s->end = 0x10000;
        } else {
            s->start = 0;
            s->end = 0x20000;
        }
        s++;
    }
}
