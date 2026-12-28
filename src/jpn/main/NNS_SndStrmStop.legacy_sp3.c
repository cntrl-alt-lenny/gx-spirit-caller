#include "../game/library_objects.h"

extern void ForceStopStrm(SndStrm *strm);

void NNS_SndStrmStop(SndStrm *strm) {
    if ((int)(strm->flags << 31) >> 31) { /* SND_STRM_SET_UP */
        ForceStopStrm(strm);
    }
}
