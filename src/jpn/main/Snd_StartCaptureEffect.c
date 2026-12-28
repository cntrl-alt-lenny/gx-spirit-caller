#include "../game/library_objects.h"

extern SndCaptureEffect gSndCaptureEffect;

extern void Snd_SelectCaptureEffect(int effect);
extern void Snd_ProcessCaptureBuffer(char *left, char *right, int size, int format, int arg);
extern int NNS_SndCaptureStartEffect(void *buffer, int size, int format, int sampleRate,
    int blocksPerBuffer, SndCaptureCallback callback, int arg);

/* Puts an output effect on: a SND_EFFECT_... value. */
int Snd_StartCaptureEffect(void *buffer, int size, int effect) {
    Snd_SelectCaptureEffect(effect);
    return NNS_SndCaptureStartEffect(buffer, size, 0, 32000, 2, Snd_ProcessCaptureBuffer,
        (int)&gSndCaptureEffect);
}
