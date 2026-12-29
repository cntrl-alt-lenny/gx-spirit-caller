#include "../game/sound_capture.h"
#include <nnsys/fnd.h>

#include "../game/library_objects.h"

extern FndList gSndStrmList;

extern int gSndStrmInitialized;

void NNS_SndStrmInit(SndStrm *strm) {
    if (gSndStrmInitialized == 0) {
        NNS_FndInitList(&gSndStrmList, 0);
        gSndStrmInitialized = 1;
    }
    strm->sleep.func = BeginSleep_stream;
    strm->sleep.arg = strm;
    strm->wake.func = EndSleep_stream;
    strm->wake.arg = strm;
    strm->channelMask = 0;
    strm->channelCount = 0;
    strm->flags &= ~SND_STRM_SET_UP;
    strm->flags &= ~SND_STRM_STARTED;
}
