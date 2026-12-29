#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include "../game/library_objects.h"

/* After sleep: clears both buffers and starts the capture again from the first block. */
void NNSi_SndCaptureEndSleep(void) {
    SndCapture *capture = &gNNSi_SndCaptureState;
    unsigned int alarms;

    if (capture->active == 0) {
        return;
    }

    capture->blockIndex = 0;
    Fill32(0, capture->buffer[0], capture->bufferSize);
    Fill32(0, capture->buffer[1], capture->bufferSize);
    DC_FlushRange(capture->buffer[0], capture->bufferSize);
    DC_FlushRange(capture->buffer[1], capture->bufferSize);

    alarms = (capture->alarmNo >= 0) ? (1u << capture->alarmNo) : 0;
    SND_StartTimer(capture->timerChannels, capture->captureMask, alarms, 0);
}
