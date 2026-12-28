#include "../game/message_queues.h"
#include "../game/capture_thread.h"

#include <nitro/os_sync.h>

extern int gSndCaptureThreadCreated;
extern int gSndCaptureMessageIndex;
extern char gSndCaptureMessageSlots[];
extern void *gSndArcCurrent;

extern void Snd_RunCaptureThread(void);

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
