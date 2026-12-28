#include "game/library_objects.h"

extern void SND_StartTimer(int channels, int capture, int alarms, int d);
extern void Pm_PrependSleepCallback(struct SndSleepCallback *arg);
extern void Pm_AppendWakeCallback(struct SndSleepCallback *arg);

int NNS_SndStrmStart(SndStrm *strm) {
    int t;

    SND_StartTimer(strm->channelMask, 0, 1 << strm->alarmNo, 0);
    t = (int)(strm->flags << 30) >> 31; /* SND_STRM_STARTED */
    if (t != 0) {
        return t;
    }
    Pm_PrependSleepCallback(&strm->sleep);
    Pm_AppendWakeCallback(&strm->wake);
    t = strm->flags | SND_STRM_STARTED;
    strm->flags = t;
    return t;
}
