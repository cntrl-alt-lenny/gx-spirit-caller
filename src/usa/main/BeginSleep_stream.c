#include <nitro/snd.h>
#include "../game/library_objects.h"

extern void SND_StopTimer(int channels, int captures, unsigned int alarms, int flags);

/* Before sleep: stops the channels and the alarm of a started stream and waits for it. */
void BeginSleep_stream(void *arg) {
    SndStrm *strm = arg;
    if ((int)(strm->flags << 30) >> 31) { /* SND_STRM_STARTED */
        int alarms = 1 << strm->alarmNo;
        int tag;

        SND_StopTimer(strm->channelMask, 0, alarms, 0);
        tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
    }
}
