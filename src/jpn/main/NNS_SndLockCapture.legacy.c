#include "../game/sound_capture.h"
#include "../game/sound_resources.h"

int NNS_SndLockCapture(int mask) {
    if (mask & gSndLockedCaptureMask) {
        return 0;
    }
    gSndLockedCaptureMask |= mask;
    return 1;
}
