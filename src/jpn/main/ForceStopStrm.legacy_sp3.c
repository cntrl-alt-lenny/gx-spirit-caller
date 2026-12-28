#include <nitro/snd.h>
#include "game/library_objects.h"

extern void SND_StopTimer(int channels, int captures, unsigned int alarms, int flags);
extern void Pm_RemoveSleepCallback(SndSleepCallback *callback);
extern void Pm_RemoveWakeCallback(SndSleepCallback *callback);
extern void ShutdownStrm(SndStrm *strm);

/* Stops the stream if it is started, then takes it off the list of set up streams. */
void ForceStopStrm(SndStrm *strm) {
    if ((int)(strm->flags << 30) >> 31) { /* SND_STRM_STARTED */
        int alarms = 1 << strm->alarmNo;
        int tag;

        SND_StopTimer(strm->channelMask, 0, alarms, 0);
        Pm_RemoveSleepCallback(&strm->sleep);
        Pm_RemoveWakeCallback(&strm->wake);
        strm->flags &= ~SND_STRM_STARTED;
        tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
    }
    ShutdownStrm(strm);
}
