#include <nitro/os_sync.h>

extern int gSndCaptureThreadCreated;
extern int gSndCaptureMessageIndex;
extern char gSndCaptureMessageQueue[];
extern char gSndCaptureMessageSlots[];
extern char gSndCaptureThread[];
extern void *gSndArcCurrent;

extern void Snd_RunCaptureThread(void);

void Snd_StartCaptureThread(int prio)
{
    if (gSndCaptureThreadCreated != 0) {
        return;
    }
    gSndCaptureMessageIndex = 0;
    OS_InitMessageQueue(gSndCaptureMessageQueue, gSndCaptureMessageSlots, 8);
    OS_CreateThread(gSndCaptureThread, Snd_RunCaptureThread, 0, &gSndArcCurrent, 0x400, prio);
    gSndCaptureThreadCreated = 1;
    OS_WakeupThreadDirect(gSndCaptureThread);
}
