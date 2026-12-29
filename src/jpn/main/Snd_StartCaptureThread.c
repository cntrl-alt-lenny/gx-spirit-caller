#include "../game/sound_capture.h"
#include "../game/sound_resources.h"
#include "../game/message_queues.h"
#include "../game/capture_thread.h"

#include <nitro/os_sync.h>

extern int gSndCaptureMessageIndex;
extern void *gSndCaptureMessageSlots[8];
#include "../game/sound_archive.h"

void Snd_StartCaptureThread(int prio)
{
    if (gSndCaptureThreadCreated != 0) {
        return;
    }
    gSndCaptureMessageIndex = 0;
    OS_InitMessageQueue(&gSndCaptureMessageQueue, gSndCaptureMessageSlots, 8);
    OS_CreateThread(&gSndCaptureThread.thread, Snd_RunCaptureThread, 0, &gSndArcCurrent, 0x400, prio);
    gSndCaptureThreadCreated = 1;
    OS_WakeupThreadDirect(&gSndCaptureThread.thread);
}
