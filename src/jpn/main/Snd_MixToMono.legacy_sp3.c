#include "../game/sound_capture.h"
#include <nitro/mi.h>

/* A SndCaptureProcess; it keeps no state. */
void Snd_MixToMono(short *a, short *b, unsigned int size, void *state)
{
    unsigned int count = size >> 1;
    unsigned int i;
    for (i = 0; i < count; i++) {
        a[i] = (a[i] + b[i] + 1) >> 1;
    }
    MIi_CpuCopyFast((int *)a, (int *)b, size);
}
