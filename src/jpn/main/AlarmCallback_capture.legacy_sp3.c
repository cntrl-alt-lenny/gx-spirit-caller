#include "../game/message_queues.h"

#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

#include "../game/library_objects.h"

typedef struct {
    SndCapture *owner;
    int size;
    int offset;
    char *left;
    char *right;
} CaptureMessage;

extern int gSndCaptureThreadCreated;
extern int gSndCaptureMessageIndex;
extern CaptureMessage gSndCaptureMessages[];

/* Queue the completed stereo block, or deliver it here without a capture thread. */
void AlarmCallback_capture(void *arg) {
    SndCapture *capture = arg;
    char *left;
    char *right;
    int size = capture->bytesPerBlock;
    int offset = size * capture->blockIndex;

    left = capture->buffer[0] + offset;
    right = capture->buffer[1] + offset;
    if (gSndCaptureThreadCreated) {
        CaptureMessage *entry = &gSndCaptureMessages[gSndCaptureMessageIndex];

        entry->owner = capture;
        entry->size = size;
        entry->offset = offset;
        entry->left = left;
        entry->right = right;
        OS_SendMessage(&gSndCaptureMessageQueue, entry, 0);
        if (++gSndCaptureMessageIndex >= 8) {
            gSndCaptureMessageIndex = 0;
        }
    } else {
        DC_InvalidateRange(left, size);
        DC_InvalidateRange(right, size);
        capture->callback(left, right, size, capture->format, capture->callbackArg);
    }
    capture->blockIndex++;
    if (capture->blockIndex >= capture->blocksPerBuffer) {
        capture->blockIndex = 0;
    }
}
