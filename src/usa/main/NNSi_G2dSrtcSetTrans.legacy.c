#include "../game/cell_animation.h"
#include "../game/library_objects.h"

void NNSi_G2dSrtcSetTrans(G2dSrtControl *srt, short x, short y) {
    if (srt->type == G2D_SRT_ENABLED) {
        srt->flags |= G2D_SRT_TRANS;
        srt->x = x;
        srt->y = y;
    }
}
