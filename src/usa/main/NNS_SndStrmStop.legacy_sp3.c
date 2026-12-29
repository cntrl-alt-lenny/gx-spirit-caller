#include "../game/sound_capture.h"
#include "../game/library_objects.h"

void NNS_SndStrmStop(SndStrm *strm) {
    if ((int)(strm->flags << 31) >> 31) { /* SND_STRM_SET_UP */
        ForceStopStrm(strm);
    }
}
