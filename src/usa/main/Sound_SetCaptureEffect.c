#include "../game/sound_state.h"

extern void Snd_SelectCaptureEffect(int effect);
extern int Snd_StartCaptureEffect(void *buffer, int size, int effect);

/* Starts a capture effect, or changes to it. Returns 0 without a capture buffer, while unk10 is not
 * negative, or if the effect does not start. */
int Sound_SetCaptureEffect(int effect) {
    char *buffer = gSound.captureBuffer;

    if (buffer == 0) {
        return 0;
    }
    if (gSound.unk10 >= 0) {
        return 0;
    }
    if (gSoundCaptureSettings.effect >= 0) {
        Snd_SelectCaptureEffect(effect);
    } else if (Snd_StartCaptureEffect(buffer, 0x3000, effect) == 0) {
        return 0;
    }
    gSoundCaptureSettings.effect = effect;
    return 1;
}
