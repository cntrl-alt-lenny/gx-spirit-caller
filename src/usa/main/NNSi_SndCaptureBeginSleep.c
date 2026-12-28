#include <nitro/snd.h>
#include "../game/library_objects.h"

extern SndCapture gNNSi_SndCaptureState;
extern void SND_StopTimer(int channels, int captures, unsigned int alarms, int flags);

/* Before sleep: stops the capture and waits for it. */
void NNSi_SndCaptureBeginSleep(void) {
    SndCapture *capture = &gNNSi_SndCaptureState;
    unsigned int alarms;
    int tag;

    if (capture->active == 0) {
        return;
    }

    alarms = (capture->alarmNo >= 0) ? (1u << capture->alarmNo) : 0;
    SND_StopTimer(capture->timerChannels, capture->captureMask, alarms, 0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}
