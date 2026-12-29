#include "../game/sound_capture.h"
#include "../game/message_queues.h"

#include "../game/capture_messages.h"
#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

/* A null message stops the capture thread. */

void Snd_RunCaptureThread(void) {
    void *msg;
    for (;;) {
        OS_ReceiveMessage(&gSndCaptureMessageQueue, &msg, 1);
        CaptureMessage *m = msg;
        if (m == 0) {
            return;
        }
        DC_InvalidateRange(m->left, m->size);
        DC_InvalidateRange(m->right, m->size);
        SndCapture *capture = m->owner;
        capture->callback(m->left, m->right, m->size, capture->format, capture->callbackArg);
    }
}
