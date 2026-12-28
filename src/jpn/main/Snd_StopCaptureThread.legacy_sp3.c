#include "../game/message_queues.h"
#include "../game/capture_thread.h"

#include <nitro/os_sync.h>

extern void *gSndCaptureThreadCreated;

void Snd_StopCaptureThread(void) {
    if (gSndCaptureThreadCreated == 0) {
        return;
    }
    gSndCaptureThreadCreated = 0;
    OS_SendMessage(&gSndCaptureMessageQueue, 0, 1);
    OS_JoinThread(&gSndCaptureThread.thread);
}
