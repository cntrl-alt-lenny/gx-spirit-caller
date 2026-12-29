#include "../game/sound_capture.h"
#include <nitro/os_cache.h>
#include "../game/library_objects.h"

/* The capture callback of the output effects: arg is the SndCaptureEffect. Runs the effect, with
 * what is called before and after it, and writes both buffers back from the cache. */
void Snd_ProcessCaptureBuffer(char *left, char *right, int size, int format, int arg) {
    SndCaptureEffect *effect = (SndCaptureEffect *)arg;

    if (effect->before != 0) {
        effect->before(left, right, size, format, effect->beforeArg);
    }

    effect->process((short *)left, (short *)right, size, effect);

    if (effect->after != 0) {
        effect->after(left, right, size, format, effect->afterArg);
    }

    DC_FlushRange(left, size);
    DC_FlushRange(right, size);
}
