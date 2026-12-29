#include "../game/heap_ops.h"
#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include "../game/sound_playback.h"
#include "../game/thread_ops.h"
#include "../game/sound_mutexes.h"

/* Sound_StopCaptureEffect  stops the capture effect */

#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
#include "../game/sound_state.h"

extern OSThread gSoundLoaderThread;
extern OSThread gSoundStreamThread;

struct SndHeap;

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
