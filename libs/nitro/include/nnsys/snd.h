/* nnsys/snd.h: NitroSystem: sound, inner functions.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_SND_H_
#define NNSYS_SND_H_

#ifdef __cplusplus
extern "C" {
#endif

void NNSi_SndCaptureStop(void);
int NNSi_SndFaderGet(void *fader);
void NNSi_SndFaderSet(void *fader, int target, int frames);

#ifdef __cplusplus
}
#endif

#endif
