#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include "../game/library_objects.h"

extern SndCaptureEffect gSndCaptureEffect;
extern char gSndCaptureEffectHistory[]; /* the history of the effects */
extern void SNDi_SetSurroundDecay(int decay);
extern void Snd_ApplyStereoDifference(short *a, short *b, unsigned int size, void *work);
extern void Snd_ApplyDelayedCrossfeed(short *a, short *b, unsigned int size, void *work);
extern void Snd_MixToMono(short *a, short *b, unsigned int size, void *state);
extern void Snd_SkipCaptureEffect(short *left, short *right, unsigned int size, void *state);

/* Chooses what the output capture does to the sound. A change of effect clears the history. */
void Snd_SelectCaptureEffect(int effect) {
    int old;
    int irq;

    old = gSndCaptureEffect.effect;
    if (effect == old)
        return;

    if (old == SND_EFFECT_SURROUND) {
        SNDi_SetSurroundDecay(0);
    }

    irq = OS_DisableIrq();
    MIi_CpuClear16(0, gSndCaptureEffectHistory, 0xc0);
    gSndCaptureEffect.effect = effect;

    switch (effect) {
    case SND_EFFECT_SURROUND:
        gSndCaptureEffect.process = Snd_ApplyStereoDifference;
        break;
    case SND_EFFECT_CROSSFEED:
        gSndCaptureEffect.process = Snd_ApplyDelayedCrossfeed;
        break;
    case SND_EFFECT_MONO:
        gSndCaptureEffect.process = Snd_MixToMono;
        break;
    case SND_EFFECT_NONE:
        gSndCaptureEffect.process = Snd_SkipCaptureEffect; /* does nothing */
        break;
    default:
        gSndCaptureEffect.process = Snd_SkipCaptureEffect;
        break;
    }

    {
        int result = OS_RestoreIrq(irq); /* the unused value is needed for the match */
        if (effect != SND_EFFECT_SURROUND) {
            return;
        }
    }

    SNDi_SetSurroundDecay(0x3000);
}
