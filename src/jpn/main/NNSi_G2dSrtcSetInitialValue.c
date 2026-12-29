#include "../game/cell_animation.h"
#include <nitro/mi.h>

#include "../game/library_objects.h"

void NNSi_G2dSrtcSetInitialValue(G2dSrtControl *control) {
    MIi_CpuClear16(0, &control->scaleX, 24);
    control->scaleX = 4096;
    control->scaleY = 4096;
}
