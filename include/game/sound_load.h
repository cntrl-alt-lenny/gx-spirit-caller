#ifndef GAME_SOUND_LOAD_H_
#define GAME_SOUND_LOAD_H_

#include "game/sound_entry.h"
#include <nitro/os_thread_queue.h>

/* Queue sound data and manage the load thread. */

extern void Sound_FillStreamBuffers(int once);
extern SoundLoadRequest *Sound_FindDataSlot(int soundId);
extern void Sound_FlushCommandsAndWait(void);
extern SoundLoadRequest *Sound_GetNextLoadRequest(SoundLoadRequest *prev);
extern struct SoundStreamPlayer *Sound_GetStream(int idx);
extern int Sound_GetStreamShortageLevel(void);
/* Set up the block list, read slots and load requests. */
extern int Sound_InitLoadState(const char *path, const char *vowPath);
extern void Sound_InitStreaming(int priority);
extern SoundLoadRequest *Sound_LoadData(int soundNo, int flags);
extern int Sound_LoadGroup(SoundLoadRequest *request, int groupNo, int flags);
extern SoundLoadRequest *Sound_LoadSoundData(int soundNo, int flags, int player);
extern int Sound_ProcessLoadQueue(void);
extern int Sound_ProcessLoadWork(void);
/* Stream callback that requests another block. */
extern void Sound_QueueStreamRefill(int status, int channelCount, void **buffers,
    unsigned int length, int format, void *arg);
extern void Sound_ReleaseBlockReferences(struct SoundLoadRequest *load);
extern void Sound_ReleaseEntryData(SoundEntry *entry);
extern int Sound_ReleaseOrReloadWaves(SoundLoadRequest *request, int flags, int release);
extern void Sound_RequestShutdown(int a);
extern void Sound_RunLoadThread(void);
extern void Sound_RunStreamThread(void);
extern void Sound_SetLoadRequest(SoundLoadRequest *request, int soundId, int flags);
extern void Sound_SetThreadWakeup(int flag);
extern OSThread *Sound_StartLoaderThread(char *stack, int size, int priority);
extern int Sound_UnlockForWaitingLoad(void);
extern void Sound_UpdateStreams(void);
extern int Sound_WakeAndCheckLoadOrLowBuffer(int wakeLoader);
extern int Sound_WakeAndCheckLoadOrLowBufferThunk(int p);

#endif /* GAME_SOUND_LOAD_H_ */
