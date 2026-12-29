#include "../game/sound_players.h"
#include "../game/sound_capture.h"
#include "../game/library_objects.h"

/* Puts an output effect on: a SND_EFFECT_... value. */
int Snd_StartCaptureEffect(void *buffer, int size, int effect) {
    Snd_SelectCaptureEffect(effect);
    return NNS_SndCaptureStartEffect(buffer, size, 0, 32000, 2, Snd_ProcessCaptureBuffer,
        (int)&gSndCaptureEffect);
}
