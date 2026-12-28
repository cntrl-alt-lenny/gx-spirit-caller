#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include "../game/library_objects.h"

extern void NNS_SndCaptureStopEffect(void);
extern SndCapture gNNSi_SndCaptureState;
extern int NNSi_SndCaptureStart(int type, char *left, char *right, unsigned int size, int format,
    int captureArg1, int captureArg2, int loop, int sampleRate, int volume, int leftPan,
    int rightPan, int blocksPerBuffer, SndCaptureCallback callback, int arg);

/* Runs the whole output through callback, block by block. buffer is halved between left and right.
 * 0 when another capture runs or this one cannot start. */
int NNS_SndCaptureStartEffect(void *buffer, int size, int format, int sampleRate,
    int blocksPerBuffer, SndCaptureCallback callback, int arg) {
    NNS_SndCaptureStopEffect();

    if (gNNSi_SndCaptureState.active != 0) {
        return 0;
    }

    Fill32(0, buffer, size);
    DC_FlushRange(buffer, size);
    return NNSi_SndCaptureStart(SND_CAPTURE_EFFECT, buffer,
        (char *)buffer + ((unsigned int)size >> 1), (unsigned int)size >> 1, format, 0, 0, 1,
        sampleRate, 0x7f, 0, 0x7f, blocksPerBuffer, callback, arg);
}
