#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include "../game/message_queues.h"

#include <nitro/os_sync.h>
#include <nitro/snd.h>

#include "../game/library_objects.h"

/* With an alarm, wait for the stop command and drain queued messages before freeing it. */
void NNSi_SndCaptureStop(void) {
    SndCapture *capture = &gNNSi_SndCaptureState;
    int hasAlarm;
    int mask;

    if (capture->active == 0) {
        return;
    }
    hasAlarm = capture->alarmNo >= 0;
    if (hasAlarm) {
        mask = 1 << capture->alarmNo;
    } else {
        mask = 0;
    }
    SND_StopTimer(capture->timerChannels, capture->captureMask, mask, 0);
    if (hasAlarm) {
        int tag = SND_GetCurrentCommandTag();

        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
        while (OS_ReceiveMessage(&gSndCaptureMessageQueue, 0, 0) != 0) {
        }
    }
    if (capture->captureMask != 0) {
        NNS_SndUnlockCapture(capture->captureMask);
    }
    if (capture->lockedChannels != 0) {
        NNS_SndUnlockChannel(capture->lockedChannels);
    }
    if (hasAlarm) {
        NNS_SndFreeAlarm(capture->alarmNo);
    }
    if (capture->type == SND_CAPTURE_EFFECT) {
        SND_SetOutputSelector(0, 0, 0, 0);
    }
    capture->active = 0;
}
