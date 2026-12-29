#include "../game/cell_animation.h"
#include "../game/library_objects.h"

void NNSi_G2dSrtcSetSRTRotZ(G2dSrtControl *srt, unsigned short rotZ) {
    if (srt->type == G2D_SRT_ENABLED) {
        srt->flags |= G2D_SRT_ROTZ;
        srt->rotZ = rotZ;
    }
}
