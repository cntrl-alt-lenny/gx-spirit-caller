#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
#include "../game/sound_state.h"

extern OSMutex gSoundStreamMutex;
extern OSMutex gSoundLoaderMutex;
extern OSThread gSoundLoaderThread;
extern OSThread gSoundStreamThread;

extern void NNS_SndStopSoundAll(void);
extern void Sound_StopCaptureEffect(void);        /* stops the capture effect */
extern void Snd_StopCaptureMode2(void);
extern int Snd_IsCaptureActive(void);
extern void Snd_StopCaptureThread(void);
struct SndHeap;
extern void NNS_SndHeapDestroy(struct SndHeap *p);
extern void OS_DestroyThread(OSThread *thread);
extern void Heap_Finalise(void *heap);

/* Stops all sounds and the stream, load and capture threads, and gives up the heaps. */
void Sound_Shutdown(void) {
    Sound_FadeOut(SOUND_ALL, 0);
    Sound_UnloadData(-1, 0);
    NNS_SndStopSoundAll();
    Sound_StopCaptureEffect();
    Sound_StopReverb(0);
    Snd_StopCaptureMode2();
    OS_LockMutex(&gSoundStreamMutex);
    OS_DestroyThread(&gSoundStreamThread);
    OS_UnlockMutex(&gSoundStreamMutex);
    OS_LockMutex(&gSoundLoaderMutex);
    OS_DestroyThread(&gSoundLoaderThread);
    OS_UnlockMutex(&gSoundLoaderMutex);
    while (Snd_IsCaptureActive() != 0) {
    }
    Snd_StopCaptureThread();
    gSound.flags = 0;
    Heap_Finalise(gSound.heap);
    NNS_SndHeapDestroy(gSound.soundHeap);
}
